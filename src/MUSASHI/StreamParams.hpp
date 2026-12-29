/* JSRF Decompilation: MUSASHI/StreamParams.hpp
The parameters the streams of the sound library take and hand out. Each kind of stream knows the ones of the kind
below it too: the windowed stream (CWindowedStream) has a window, the looping and the memory stream (CLoopingStream,
CMemStream) also loops, and a file's stream (CFileStream) also how it reads ahead. `size` says which is meant.
*/

#ifndef STREAMPARAMS_HPP
#define STREAMPARAMS_HPP

// The members that count, in `flags`
enum {
	STREAM_PARAM_WINDOW_START = 0x001,
	STREAM_PARAM_WINDOW_END = 0x002,
	STREAM_PARAM_LOOP_COUNT = 0x004,
	STREAM_PARAM_LOOP_START = 0x008,
	STREAM_PARAM_LOOP_END = 0x010,
	STREAM_PARAM_SILENCE = 0x020,
	STREAM_PARAM_LOOP_INDEX = 0x040,
	STREAM_PARAM_BLOCK_ALIGN = 0x080,
	STREAM_PARAM_CHUNK_SIZE = 0x100,
	STREAM_PARAM_PERIOD = 0x200
};

struct WindowParams {
	DWORD size;          // 0x00 of the whole record
	DWORD flags;         // 0x04 STREAM_PARAM_*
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

#define DVD_SECTOR_SIZE 2048

// How a stream reads and, where it can, writes
#define XMO_DIRECT    0x02         // straight between the file and the caller, for whole sectors
#define XMO_LOOP      0x04         // go on at the start of the loop at its end
#define XMO_REWIND    0x08         // read from the start
#define XMO_FILL      0x10         // fill what is missing with silence; writing: the source is the byte to fill with
#define XMO_STREAM    0x20         // the other side of a memory stream is a stream; a file is read by its thread
#define XMO_ONE_LOOP  0x40         // with XMO_LOOP: silence from the end of the loop on
#define XMO_SUSPENDED 0x80         // the thread of a file waits for SetRunning

#endif
