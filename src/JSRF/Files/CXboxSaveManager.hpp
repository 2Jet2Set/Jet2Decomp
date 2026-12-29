/* JSRF Decompilation: JSRF/Files/CXboxSaveManager.hpp
Saved games on the hard disk and memory units (g_XboxSaveManager).
*/

#ifndef CXBOXSAVEMANAGER_HPP
#define CXBOXSAVEMANAGER_HPP

#include <xtl.h>
#include "MotionFile.hpp"

// What is known of the save on one of the nine drives
struct SXboxSaveInfoHeader {
	BOOL   devicePresent;
	BOOL   unused_0x04;
	BOOL   spaceAvailable;
	int    signState;
	WCHAR  saveName[32];
};

struct CXboxSaveManager {
	// nothing uses these
	unsigned unused0x0;
	unsigned unused0x4; // 0xFFFFFFFF
	unsigned unused0x8;

	~CXboxSaveManager() { }

	BOOL LoadGame(char cDriveLetter, void* lpvFileBuffer, DWORD unused);
	int GetBlocksNeeded(DWORD dwHeaderNo);
	int CheckFileSignature(char cDriveLetter, char* unused);
	int CheckSaveSignature();
	BOOL SaveGame(char cDriveLetter, void* lpvSaveData, DWORD unused);
	BOOL ReadSaveHeader(DWORD dwHeaderNo, SXboxSaveInfoHeader* buffer);
	BOOL ReadSaveHeaders(SXboxSaveInfoHeader* buffer);
	BOOL CanSave(SXboxSaveInfoHeader* buffer);
	BOOL SaveDataExists(SXboxSaveInfoHeader* buffer);

	void Nop3Arg(int header, int wideName, char* name);   // does nothing
};
extern CXboxSaveManager g_XboxSaveManager;
extern char g_saveFileName[];

#endif
