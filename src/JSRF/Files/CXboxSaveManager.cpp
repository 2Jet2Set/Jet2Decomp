/* JSRF Decompilation: JSRF/Files/CXboxSaveManager.cpp
Object 0x00046A60-0x0004715F: CXboxSaveManager, the save file on the hard disk and the memory units, with the names
of the media and the global, whose members are never read. The compiler puts a global that has a destructor last in
the .data of its object. Its initializer only registers the destructor, which is empty.
*/

#include <string.h>
#include "SaveData.hpp"
#include "CXboxSaveManager.hpp"
#include "FileManager.hpp"
#include "../Event/Event.hpp"

// Address: 0x001F9668
// Name of the save file in the save game directory
char g_saveFileName[] = "JSRFDATA.SAV";

// Address: 0x001F9678
// Name of the save game
WCHAR g_jsrfSaveGameName[] = L"JSRF Game Save Data";

// Address: 0x001F96A0
char * g_saveMediaNamesJapanese[9] = {
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202P\202`",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202P\202a",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202Q\202`",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202Q\202a",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202R\202`",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202R\202a",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202S\202`",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\202S\202a",
	"\203n\201[\203h\203f\203B\203X\203N"
};

// Address: 0x001F96C4
char * g_saveMediaNamesEnglish[9] = {
	"MEMORY UNIT 1A",
	"MEMORY UNIT 1B",
	"MEMORY UNIT 2A",
	"MEMORY UNIT 2B",
	"MEMORY UNIT 3A",
	"MEMORY UNIT 3B",
	"MEMORY UNIT 4A",
	"MEMORY UNIT 4B",
	"XBOX HARD DISK"
};

// Address: 0x001F96E8
char * g_saveMediaNamesFrench[9] = {
	"CARTE MEMOIRE 1A",
	"CARTE MEMOIRE 1B",
	"CARTE MEMOIRE 2A",
	"CARTE MEMOIRE 2B",
	"CARTE MEMOIRE 3A",
	"CARTE MEMOIRE 3B",
	"CARTE MEMOIRE 4A",
	"CARTE MEMOIRE 4B",
	"DISQUE DUR XBOX"
};

// Address: 0x001F970C
char * g_saveMediaNamesGerman[9] = {
	"MEMORY UNIT 1A",
	"MEMORY UNIT 1B",
	"MEMORY UNIT 2A",
	"MEMORY UNIT 2B",
	"MEMORY UNIT 3A",
	"MEMORY UNIT 3B",
	"MEMORY UNIT 4A",
	"MEMORY UNIT 4B",
	"XBOX-FESTPLATTE"
};

// Address: 0x001F9730
char * g_saveMediaNamesSpanish[9] = {
	"  UM 1A", "  UM 1B", "  UM 2A", "  UM 2B", "  UM 3A", "  UM 3B", "  UM 4A", "  UM 4B",
	"disco de memoria"
};

// Address: 0x001F9754
char ** g_saveMediaNames[5] = {
	g_saveMediaNamesJapanese, g_saveMediaNamesEnglish, g_saveMediaNamesFrench, g_saveMediaNamesGerman,
	g_saveMediaNamesSpanish
};

// Address: 0x001F9768
int g_memoryUnitSlots[8][2] = { { 0, 0 }, { 0, 1 }, { 1, 0 }, { 1, 1 }, { 2, 0 }, { 2, 1 }, { 3, 0 }, { 3, 1 } };

// Address: 0x00046A60
// Status: matching
// Reads the save file of the drive into lpvFileBuffer, skipping its
// signature. The third argument is not used.
BOOL CXboxSaveManager::LoadGame(char cDriveLetter, void * lpvFileBuffer, DWORD unused) {
	DWORD cbData = g_SaveData.GetSaveDataSize() * 3 + 76;
	char  szDrive[] = "X:\\";
	char  szSaveDir[304];
	char  szPath[304];
	szDrive[0] = cDriveLetter;
	if (XCreateSaveGame(szDrive, g_jsrfSaveGameName, OPEN_EXISTING, 0, szSaveDir, MAX_PATH) != ERROR_SUCCESS) {
		return FALSE;
	}
	wsprintf(szPath, "%s%s", szSaveDir, g_saveFileName);
	HANDLE hFile = CreateFile(szPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile != NULL) {
		BYTE  signature[20];
		DWORD dwRead;
		if (!ReadFile(hFile, signature, sizeof signature, &dwRead, NULL)) {
			CloseHandle(hFile);
		} else {
			BOOL bRead = ReadFile(hFile, lpvFileBuffer, cbData, &dwRead, NULL);
			CloseHandle(hFile);
			return bRead != FALSE;
		}
	}
	return FALSE;
}

// Address: 0x00046B60
// Status: matching
// The high half of the free space is written back from the 64-bit value (test ecx, ecx; mov [esp+0x14], ecx; ja).
// Memory-unit blocks (16 KB) still needed for a save; only header 8 (the
// hard disk, drive U) is checked.
int CXboxSaveManager::GetBlocksNeeded(DWORD dwHeaderNo) {
	int  nBlocks = 0;
	char driveBuf1[] = "X:\\";
	if (dwHeaderNo == 8) {
		char driveBuf2[] = "X:\\";
		DWORD dwNeeded = g_SaveData.GetSaveDataSize() * 3 + 0x8060;
		ULARGE_INTEGER avail;
		ULARGE_INTEGER total;
		ULARGE_INTEGER totalFree;
		char savePathBuf[304];
		driveBuf2[0] = 'U';
		BOOL bEnough = FALSE;
		if (GetDiskFreeSpaceEx(driveBuf2, &avail, &total, &totalFree)) {
			avail.u.HighPart = (DWORD)(avail.QuadPart >> 32);
			if (avail.u.HighPart > 0 || avail.u.LowPart >= dwNeeded) {
				bEnough = TRUE;
			}
		}
		if (!bEnough) {
			DWORD dwFreeBlocks = avail.u.LowPart >> 14;
			driveBuf1[0] = 'U';
			if (XCreateSaveGame(driveBuf1, g_jsrfSaveGameName, OPEN_EXISTING, 0, savePathBuf, MAX_PATH) != ERROR_SUCCESS) {
				nBlocks = 5 - dwFreeBlocks;
			} else {
				nBlocks = 3 - dwFreeBlocks;
			}
		}
	}
	return nBlocks;
}

// Address: 0x00046C40
// Status: matching
// Checks the signature of the save file of the drive: 1 if it is valid, -1
// if the file is damaged, 0 if there is none. The second argument is not
// used.
// Spelling: early returns after the file is open, with the size test as two
// ifs (as one || condition the shared CloseHandle exit moves to the ReadFile
// test), the open file as an if around the rest (its return 0 is the last
// block), and memset for the computed signature (five dword stores; an = { 0 }
// initializer gives byte stores).
int CXboxSaveManager::CheckFileSignature(char cDriveLetter, char * unused) {
	char szDrive[] = "X:\\";
	char szSaveDir[304];
	char szPath[304];
	szDrive[0] = cDriveLetter;
	if (XCreateSaveGame(szDrive, g_jsrfSaveGameName, OPEN_EXISTING, 0, szSaveDir, MAX_PATH) != ERROR_SUCCESS) {
		return 0;
	}
	wsprintf(szPath, "%s%s", szSaveDir, g_saveFileName);
	HANDLE hFile = CreateFile(szPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile != NULL) {
		DWORD cbData = g_SaveData.GetSaveDataSize() * 3 + 76;
		DWORD dwSizeHigh;
		DWORD dwSize = GetFileSize(hFile, &dwSizeHigh);
		if (dwSizeHigh > 0) {
			CloseHandle(hFile);
			return -1;
		}
		if (dwSize != cbData + 20) {
			CloseHandle(hFile);
			return -1;
		}
		DWORD dwRead;
		BYTE  computed[20];
		BYTE  stored[20];
		memset(computed, 0, sizeof computed);
		if (!ReadFile(hFile, stored, sizeof stored, &dwRead, NULL)) {
			CloseHandle(hFile);
			return -1;
		}
		BYTE * lpData = (BYTE *)AllocVirtual(cbData);
		if (lpData == NULL) {
			CloseHandle(hFile);
			return -1;
		}
		if (!ReadFile(hFile, lpData, cbData, &dwRead, NULL)) {
			CloseHandle(hFile);
			virtualFree(lpData);
			return -1;
		}
		CloseHandle(hFile);
		HANDLE hCalcSig = XCalculateSignatureBegin(0);
		if (hCalcSig == INVALID_HANDLE_VALUE) {
			virtualFree(lpData);
			return -1;
		}
		if (XCalculateSignatureUpdate(hCalcSig, lpData, cbData) != ERROR_SUCCESS) {
			virtualFree(lpData);
			XCalculateSignatureEnd(hCalcSig, NULL);
			return -1;
		}
		XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
		if (memcmp(computed, stored, sizeof computed) != 0) {
			virtualFree(lpData);
			return -1;
		}
		virtualFree(lpData);
		return 1;
	}
	return 0;
}

// Address: 0x00046E10
// Status: matching
int CXboxSaveManager::CheckSaveSignature() {
	return CheckFileSignature('U', g_saveFileName);
}

// Address: 0x00046E20
// Status: matching
// Writes the signature and the save data; a failed write deletes the file.
// The third argument is not used.
// Spelling as CheckFileSignature: the open file as an if around the rest, memset for the
// signature, and the last test as two ifs (each jumps into a different earlier
// copy of the DeleteFile exit).
BOOL CXboxSaveManager::SaveGame(char cDriveLetter, void * lpvSaveData, DWORD unused) {
	DWORD cbData = g_SaveData.GetSaveDataSize() * 3 + 76;
	char  szDrive[] = "X:\\";
	char  saveFilepath[304];
	char  saveDir[304];
	szDrive[0] = cDriveLetter;
	if (XCreateSaveGame(szDrive, g_jsrfSaveGameName, OPEN_ALWAYS, 0, saveDir, MAX_PATH) != ERROR_SUCCESS) {
		return FALSE;
	}
	wsprintf(saveFilepath, "%s%s", saveDir, g_saveFileName);
	DeleteFile(saveFilepath);
	HANDLE hFile = CreateFile(saveFilepath, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile != NULL) {
		BYTE signature[20];
		memset(signature, 0, sizeof signature);
		HANDLE hCalcSig = XCalculateSignatureBegin(0);
		if (hCalcSig == INVALID_HANDLE_VALUE) {
			CloseHandle(hFile);
			return FALSE;
		}
		if (XCalculateSignatureUpdate(hCalcSig, (BYTE *)lpvSaveData, cbData) != ERROR_SUCCESS) {
			CloseHandle(hFile);
			XCalculateSignatureEnd(hCalcSig, NULL);
			return FALSE;
		}
		XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)signature);
		DWORD dwWritten;
		if (!WriteFile(hFile, signature, sizeof signature, &dwWritten, NULL)) {
			CloseHandle(hFile);
			DeleteFile(saveFilepath);
			return FALSE;
		}
		if (dwWritten != sizeof signature) {
			CloseHandle(hFile);
			DeleteFile(saveFilepath);
			return FALSE;
		}
		BOOL bWritten = WriteFile(hFile, lpvSaveData, cbData, &dwWritten, NULL);
		CloseHandle(hFile);
		if (!bWritten) {
			DeleteFile(saveFilepath);
			return FALSE;
		}
		if (dwWritten != cbData) {
			DeleteFile(saveFilepath);
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00046FD0
// Status: matching
// Fills one header; only header 8 (the hard disk) is real. Always returns
// FALSE.
BOOL CXboxSaveManager::ReadSaveHeader(DWORD dwHeaderNo, SXboxSaveInfoHeader * buffer) {
	buffer->devicePresent     = FALSE;
	buffer->unused_0x04 = FALSE;
	buffer->spaceAvailable = FALSE;
	buffer->signState      = 0;
	buffer->saveName[0]    = 0;
	if (dwHeaderNo == 8) {
		XGetDevices(&XDEVICE_TYPE_MEMORY_UNIT_TABLE);
		buffer->devicePresent     = TRUE;
		buffer->unused_0x04 = TRUE;
		char  szDrive[] = "X:\\";
		DWORD dwNeeded = g_SaveData.GetSaveDataSize() * 3 + 0x8060;
		ULARGE_INTEGER avail;
		ULARGE_INTEGER total;
		ULARGE_INTEGER totalFree;
		szDrive[0] = 'U';
		if (GetDiskFreeSpaceEx(szDrive, &avail, &total, &totalFree) && (avail.u.HighPart > 0 || avail.u.LowPart >= dwNeeded)) {
			buffer->spaceAvailable = TRUE;
		}
		buffer->signState = CheckFileSignature('U', g_saveFileName);
	}
	return FALSE;
}

// Address: 0x00047080
// Status: matching
BOOL CXboxSaveManager::ReadSaveHeaders(SXboxSaveInfoHeader * buffer) {
	BOOL ret = FALSE;
	for (int i = 0; i < 9; i++, buffer++) {
		if (ReadSaveHeader(i, buffer) > 0) {
			ret = TRUE;
		}
	}
	return ret;
}

// Address: 0x000470C0
// Status: matching
BOOL CXboxSaveManager::CanSave(SXboxSaveInfoHeader * buffer) {
	SXboxSaveInfoHeader headers[9];
	if (buffer == NULL) {
		buffer = headers;
	}
	ReadSaveHeaders(buffer);
	for (int i = 0; i < 9; i++) {
		if (buffer[i].spaceAvailable || buffer[i].signState > 0) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00047110
// Status: matching
BOOL CXboxSaveManager::SaveDataExists(SXboxSaveInfoHeader * buffer) {
	SXboxSaveInfoHeader headers[9];
	if (buffer == NULL) {
		buffer = headers;
	}
	ReadSaveHeaders(buffer);
	for (int i = 0; i < 9; i++) {
		if (buffer[i].signState > 0) {
			return TRUE;
		}
	}
	return FALSE;
}

void CXboxSaveManager::Nop3Arg(int header, int wideName, char * name) {
}

// Address: 0x0018AE00
// Status: matching
// Symbol: _$E1
// Address: 0x0018CA00
// Status: matching
// Symbol: _$E2
// Address: 0x001F97A8
CXboxSaveManager g_XboxSaveManager = { 0, 0xFFFFFFFF, 0 };
