/* JSRF Decompilation: JSRF/Files/ProgressFileLoaders.cpp
Object 0x00033800-0x00033B3F: the file types 27 and 28 of FileManager
(empty types: one init for both, a check and a get each) and eFILETYPE_PROGRESS
(23): the Progress file A:\Media\Progress\Progress.dat, whose first three sections
become models and whose fourth, a motion, is copied. Functions are in original
address order, and the callee BuildProgressModels comes before its caller readProgress.

*/

#include <string.h>
#include "ProgressFileLoaders.hpp"

// Address: 0x00033800
// Status: matching
// Symbol: ?initEmptyFile@FileManager@@QAEHI@Z
// The init of the file types 27 and 28: nothing to prepare, so the read is not
// started (the folded copy shared with the identical methods of other classes).
BOOL FileManager::initEmptyFile(UINT id) {
	return TRUE;
}

// Address: 0x00033810
// Status: matching
// Check of the file type 27.
BOOL FileManager::CheckFile27(UINT id) {
	return this->file27Done;
}

// Address: 0x00033820
// Status: matching
// Getter of the file type 27: the address of its members, once it is set.
void * FileManager::GetFile27(UINT id, UINT y, UINT z) {
	if (this->file27Done) {
		return &this->file27File;
	}
	return NULL;
}

// Address: 0x00033840
// Status: matching
// Check of the file type 28.
BOOL FileManager::CheckFile28(UINT id) {
	return this->file28Done;
}

// Address: 0x00033850
// Status: matching
// Getter of the file type 28: the address of its members, once it is set.
void * FileManager::GetFile28(UINT id, UINT y, UINT z) {
	if (this->file28Done) {
		return &this->file28File;
	}
	return NULL;
}

// Address: 0x00033870
// Status: matching
// Init of the Progress file: nothing read yet.
BOOL FileManager::initProgress(UINT id) {
	this->progressReadStatus = 0;
	return TRUE;
}

// Address: 0x00033890
// Status: matching
// Check of the Progress file: whether it is read.
BOOL FileManager::checkProgress(UINT id) {
	return this->progressRead;
}

// Address: 0x000338A0
// Status: matching
// Getter of the Progress file: the three models and the motion, once read.
void * FileManager::getProgress(UINT id, UINT y, UINT z) {
	if (this->progressRead != 0) {
		return this->progressModels;
	}
	return NULL;
}

// Address: 0x000338C0
// Status: matching
// Free function of the Progress file: forgets that it is read and deletes the motion and
// the models.
void FileManager::freeProgress(UINT id) {
	this->progressRead = 0;
	if (this->progressMotion != NULL) {
		operator delete(this->progressMotion);
		this->progressMotion = NULL;
	}
	for (UINT i = 0; i < 3; i++) {
		if (this->progressModels[i] != NULL) {
			delete this->progressModels[i];
			this->progressModels[i] = NULL;
		}
	}
}

// Address: 0x00033920
// Status: matching
// Builds the objects of Progress.dat: the sections 0 to 2 each make a CModel (flag
// 0x40 set, drawn through the model interface), the section 3 is copied and its
// offsets relocated; an empty section leaves a null.
// The entry of each pass is taken from `next` at the top of the body (entry = next;
// next = ...): VC7 then enters the loop by a jump over that copy, as the original does.
// Advancing entry in the for increment or at the bottom reloads it there instead and
// swaps the registers of i and this.
void FileManager::BuildProgressModels(void * fileBuf) {
	BYTE * file = (BYTE *)fileBuf;
	FileSectionEntry * next = &((FileSection *)file)->first;
	for (UINT i = 0; i < ((FileSection *)file)->count; i++) {
		FileSectionEntry * entry = next;
		next = (FileSectionEntry *)(file + entry->next);
		switch (i) {
		case 0:
		case 1:
		case 2:
			if (entry->size > 0) {
				FileSectionEntry * data = &((FileSection *)(file + entry->offset))->first;
				RelocateModel(file + entry->offset, data);
				this->progressModels[i] = new CModel;
				this->progressModels[i]->flags &= ~0x40;
				this->progressModels[i]->flags |= 0x40;
				this->progressModels[i]->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)data);
				this->progressModels[i]->flags &= ~1;
				this->progressModels[i]->flags &= ~8;
			} else {
				this->progressModels[i] = NULL;
			}
			break;
		case 3: {
			UINT size = entry->size;
			if (size > 0) {
				this->progressMotion = operator new(size);
				memcpy(this->progressMotion, file + entry->offset, size);
				RelocateMotion(this->progressMotion);
			} else {
				this->progressMotion = NULL;
			}
		}
		}
	}
}

// Address: 0x00033A80
// Status: matching
// Reader of the Progress file.
BOOL FileManager::readProgress() {
	char path[256];
	switch (this->progressReadStatus) {
	case 0:
		if (this->progressRead != 0) {
			return TRUE;
		}
		wsprintf(path, "A:\\Media\\Progress\\Progress.dat");
		if (!this->BeginReadFromPath(path, &this->progressBuf)) {
			return FALSE;
		}
		this->progressReadStatus = 1;
	case 1:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildProgressModels(this->progressBuf);
		VirtualFree(this->progressBuf, 0, MEM_RELEASE);
		this->progressBuf = NULL;
		this->progressReadStatus = 2;
	case 2:
		this->progressRead = 1;
		return TRUE;
	}
	return FALSE;
}
