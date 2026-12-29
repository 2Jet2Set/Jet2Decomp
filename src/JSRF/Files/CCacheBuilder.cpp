/* JSRF Decompilation: JSRF/Files/CCacheBuilder.cpp
CCacheBuilder, the action that fills the Z: drive with the files of the cache tables, and the functions that
start and control it.
*/

#include <string.h>
#include "CCacheBuilder.hpp"
#include "../Event/ActSequence.hpp"
#include "Files.hpp"
#include "FileTypeReaders.hpp"

// Address: 0x00024C90
// Status: matching
CCacheBuilder::CCacheBuilder(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	this->active = FALSE;
	this->nextTable = 0;
	this->pathIndex = 0;
	this->state = eCACHESTATE_PICKTABLE;
	this->cacheTablePaths = NULL;
	this->pathCnt = 0;
	this->currentTable = -1;
	memset(this->done, 0, sizeof(this->done));
}

// Address: 0x00025020
// Status: matching
// CCacheBuilder::`scalar_deleting_destructor', generated with the vtable of the
// constructor.

// Address: 0x00025040
// Status: matching
void CCacheBuilder::Exec0Default() {
	switch (this->state) {
	case eCACHESTATE_PICKTABLE:
		if (this->active != 1) {
			return;
		}
		if (this->currentTable == this->nextTable) {
			this->state = eCACHESTATE_PICKFILE;
			this->pathIndex++;
		} else {
			UINT tried;
			for (tried = 0; tried < 9; tried++) {
				if (!this->checkCacheCheckpoint(this->nextTable)) {
					this->currentTable = this->nextTable;
					this->pathIndex = 0;
					if (this->cacheTablePaths != NULL) {
						FileFree(eFILETYPE_CACHE, 0);
					}
					this->cacheTablePaths = NULL;
					this->state = eCACHESTATE_QUEUETABLE;
					return;
				}
				this->nextTable++;
				if (this->nextTable >= 9) {
					this->nextTable = 0;
				}
			}
			if (tried == 9) {
				this->currentTable = 9;
				this->state = eCACHESTATE_TABLEDONE;
				return;
			}
		}
	case eCACHESTATE_PICKFILE: {
		if (this->active == 1) {
			// a defect: only the bit of the first path is tested, so the loop stops at once or runs to the end
			UINT index;
			for (index = this->pathIndex; index < this->pathCnt; index++) {
				UINT word = this->pathIndex / 32;
				UINT bit = this->pathIndex - word * 32;
				if (((1 << bit) & this->done[this->currentTable * 8 + word]) == 0) {
					this->pathIndex = index;
					this->state = eCACHESTATE_QUEUEFILE;
					break;
				}
			}
			if (index == this->pathCnt) {
				this->state = eCACHESTATE_TABLEDONE;
			}
			return;
		}
		this->state = eCACHESTATE_PICKTABLE;
		return;
	}
	case eCACHESTATE_QUEUEFILE:
		if (!this->cacheTablePathExists(this->pathIndex)) {
			if (!FileQueue(eFILETYPE_CACHETABLEENTRY, (UINT)this->cacheTablePaths[this->pathIndex])) {
				return;
			}
			this->state = eCACHESTATE_WAITFORFILE;
		} else {
			this->state = eCACHESTATE_FILEDONE;
			return;
		}
	case eCACHESTATE_WAITFORFILE:
		if (!FileCheck(eFILETYPE_CACHETABLEENTRY, 0)) {
			return;
		}
		if (FileGet(eFILETYPE_CACHETABLEENTRY, 0, 0, 0) == NULL) {
			this->state = eCACHESTATE_PICKTABLE;
			return;
		}
		this->state = eCACHESTATE_FILEDONE;
		FileFree(eFILETYPE_CACHETABLEENTRY, 0);
	case eCACHESTATE_FILEDONE:
		this->SetDoneBit(this->pathIndex, 1);
		if (!this->IsTableDone()) {
			this->state = eCACHESTATE_PICKTABLE;
			return;
		}
		this->state = eCACHESTATE_TABLEDONE;
	case eCACHESTATE_TABLEDONE:
		if (!this->writeCacheCheckpoint()) {
			return;
		}
		if (this->currentTable != 9) {
			this->state = eCACHESTATE_PICKTABLE;
			this->nextTable = this->currentTable + 1;
			if (this->nextTable < 9) {
				return;
			}
			this->nextTable = 0;
			return;
		}
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	case eCACHESTATE_QUEUETABLE:
		if (!FileQueue(eFILETYPE_CACHE, this->currentTable)) {
			return;
		}
		this->state = eCACHESTATE_READTABLE;
	case eCACHESTATE_READTABLE: {
		if (!FileCheck(eFILETYPE_CACHE, 0)) {
			return;
		}
		SCacheTable * cacheTbl = (SCacheTable *)FileGet(eFILETYPE_CACHE, 0, 0, 0);
		if (cacheTbl != NULL) {
			this->pathCnt = cacheTbl->count;
			this->cacheTablePaths = cacheTbl->paths;
			this->state = eCACHESTATE_PICKFILE;
			return;
		}
		this->nextTable++;
		if (this->nextTable >= 9) {
			this->nextTable = 0;
		}
		this->state = eCACHESTATE_PICKTABLE;
		return;
	}
	default:
		return;
	}
}

// Address: 0x00024CF0
// Status: matching
CCacheBuilder::~CCacheBuilder() {
	if (this->state == eCACHESTATE_WAITFORFILE) {
		freeCurrentFile();
	}
	FileFree(eFILETYPE_CACHE, 0);
	this->cacheTablePaths = NULL;
}

// Address: 0x00024D60
// Status: matching
// Sets the done bit of a path of the table being worked on to value.
void CCacheBuilder::SetDoneBit(UINT pathIndex, int value) {
	UINT word = pathIndex / 32;
	UINT bit = pathIndex - word * 32;
	this->done[this->currentTable * 8 + word] &= ~(1 << bit);
	this->done[this->currentTable * 8 + word] |= value << bit;
}

// Address: 0x00024DB0
// Status: matching
// Whether every path of the table has its done bit.
BOOL CCacheBuilder::IsTableDone() {
	UINT last = (this->pathCnt - 1) / 32;
	int bit = this->pathCnt - last * 32 - 1;
	if ((((1 << bit) * 2 - 2) | 1) != this->done[this->currentTable * 8 + last]) {
		return FALSE;
	}
	// a defect: n was to count down; it runs up into the last word, so a table of more than 32 paths is never
	// done here (eCACHESTATE_PICKFILE finds its end)
	int n = last - 1;
	if (n >= 0) {
		DWORD * word = &this->done[this->currentTable * 8 + n];
		do {
			if (*word != 0xFFFFFFFF) {
				return FALSE;
			}
			n++;
			word++;
		} while (n >= 0);
	}
	return TRUE;
}

// Address: 0x00024E10
// Status: matching
// Whether the file of a path of the cache table is already on the Z: drive.
BOOL CCacheBuilder::cacheTablePathExists(UINT index) {
	char pathBuf[260];
	if (this->cacheTablePaths != NULL) {
		char * src = this->cacheTablePaths[index];
		char * dst = pathBuf;
		char c;
		do {
			c = *src;
			src++;
			*dst = c;
			dst++;
		} while (c != '\0');
		pathBuf[0] = 'Z';
		return FileExists(pathBuf) != 0;
	}
	return TRUE;
}

// Address: 0x00024E70
// Status: matching
// Creates the marker file of the table being worked on.
BOOL CCacheBuilder::writeCacheCheckpoint() {
	char pathBuf[260];
	if (this->currentTable != 9) {
		wsprintf(pathBuf, "Z:\\Media\\Cache\\JSRF_CACHE_COMPLETE%02d.CMP", this->currentTable);
	} else {
		strcpy(pathBuf, "Z:\\Media\\Cache\\JSRF_CACHE_COMPLETE.CMP");
	}
	HANDLE f = CreateFile(pathBuf, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_NO_BUFFERING, NULL);
	if (f != INVALID_HANDLE_VALUE) {
		CloseHandle(f);
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00024EF0
// Status: matching
BOOL CCacheBuilder::checkCacheCheckpoint(UINT checkpointId) {
	char pathBuf[260];
	if (checkpointId != 9) {
		wsprintf(pathBuf, "Z:\\Media\\Cache\\JSRF_CACHE_COMPLETE%02d.CMP", checkpointId);
	} else {
		strcpy(pathBuf, "Z:\\Media\\Cache\\JSRF_CACHE_COMPLETE.CMP");
	}
	return FileExists(pathBuf) != 0;
}

// Address: 0x00024F50
// Status: matching
void StartBuildCacheIfNeeded(CActSequence * lpSeq) {
	if (!FileExists("Z:\\Media\\Cache\\JSRF_CACHE_COMPLETE.CMP")) {
		if (g_lpActMan->GetAction(eACTID_CACHEBUILDER) == NULL) {
			new CCacheBuilder(lpSeq, eACTID_CACHEBUILDER, eACTFLAG_NONE);
		}
	}
}

// Address: 0x00024FD0
// Status: matching
void activateCacheBuilder(UINT table) {
	CCacheBuilder * cacheBuilder = (CCacheBuilder *)g_lpActMan->GetAction(eACTID_CACHEBUILDER);
	if (cacheBuilder != NULL) {
		cacheBuilder->active = TRUE;
		if (table < 9) {
			cacheBuilder->nextTable = table;
		}
	}
}

// Address: 0x00025000
// Status: matching
void deactivateCacheBuilder() {
	CCacheBuilder * cacheBuilder = (CCacheBuilder *)g_lpActMan->GetAction(eACTID_CACHEBUILDER);
	if (cacheBuilder != NULL) {
		cacheBuilder->active = FALSE;
	}
}
