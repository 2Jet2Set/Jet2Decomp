/* JSRF Decompilation: JSRF/Files/TalkEventFiles.hpp
A talk event read by FileManager (eFILETYPE 8), which CTalkEvent plays, and the files the talk events come from. */

#ifndef TALKEVENTFILES_HPP
#define TALKEVENTFILES_HPP

#include <xtl.h>

struct CameraAnim;

// A talk event (0xDC bytes, a list node of FileManager + 0x1584): the text of
// a talk (D:\Media\Event\TalkEvent) in the language that was current when it
// was read, with the camera animations of TalkCam.bin. The arrays of five are
// indexed by language (eLANGUAGE); a talk has lines, a line has pages.
struct TalkEventNode {
	int            id;                 // 0x00
	UINT           language;           // 0x04, it also selects the row of the names
	DWORD          flags;              // 0x08, bit 1: no text
	UINT           lineCounts[5];      // 0x0C
	UINT *         lineCharacters[5];  // 0x20, the character of each line ([0] is used)
	UINT *         lineStyles[5];      // 0x34, by line: index in g_talkWindows
	UINT *         secondBoxFlags[5];  // 0x48, by line: window 4 becomes 5
	UINT *         pageCounts[5];      // 0x5C, by line: the number of pages
	UINT *         lineWaits[5];
	UINT **        pageFrames[5];      // 0x84, by line and page: the frames it stays
	DWORD          charDelay;          // 0x98, 2 or 4 (Japanese), passed to ShowMessageWithResponses
	DWORD          unused_0x9C;
	DWORD          unused_0xA0;
	char **        texts;              // 0xA4, the text of each line in the current language
	CameraAnim *   anims[4];      // 0xA8, the camera animations (TalkCam.bin)
	struct CameraBlock * animInputs[4]; // 0xB8, the camera each starts from
	DWORD          roll;               // 0xC8, 1, 2 or 3: camera roll
	DWORD          readPending;
	TalkEventNode * next;              // 0xD0
	TalkEventNode * prev;              // 0xD4
	void *         camFile;            // 0xD8, TalkCam.bin
};

// The mapping from talk event ids to files
struct TalkEventMapping {
	int    id;       // -1 ends the table
	char * filename;
	DWORD  roll;
};
extern TalkEventMapping talkEventMapping[301];
UINT getTalkEventMappingIndex(UINT id);

#endif
