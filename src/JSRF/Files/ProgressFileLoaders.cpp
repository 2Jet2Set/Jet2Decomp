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
	return this->file27.done;
}

// Address: 0x00033820
// Status: matching
// Getter of the file type 27: the address of its members, once it is set.
void * FileManager::GetFile27(UINT id, UINT y, UINT z) {
	if (this->file27.done) {
		return &this->file27;
	}
	return NULL;
}

// Address: 0x00033840
// Status: matching
// Check of the file type 28.
BOOL FileManager::CheckFile28(UINT id) {
	return this->file28.done;
}

// Address: 0x00033850
// Status: matching
// Getter of the file type 28: the address of its members, once it is set.
void * FileManager::GetFile28(UINT id, UINT y, UINT z) {
	if (this->file28.done) {
		return &this->file28;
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
	return this->progress.read;
}

// Address: 0x000338A0
// Status: matching
// Getter of the Progress file: the three models and the motion, once read.
void * FileManager::getProgress(UINT id, UINT y, UINT z) {
	if (this->progress.read != 0) {
		return &this->progress;
	}
	return NULL;
}

// Address: 0x000338C0
// Status: matching
// Free function of the Progress file: forgets that it is read and deletes the motion and
// the models.
void FileManager::freeProgress(UINT id) {
	this->progress.read = 0;
	if (this->progress.motion != NULL) {
		operator delete(this->progress.motion);
		this->progress.motion = NULL;
	}
	for (UINT i = 0; i < 3; i++) {
		if (this->progress.models[i] != NULL) {
			delete this->progress.models[i];
			this->progress.models[i] = NULL;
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
void FileManager::BuildProgressModels(FileSection * file) {
	FileSectionEntry * next = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * entry = next;
		next = (FileSectionEntry *)((BYTE *)file + entry->next);
		switch (i) {
		case 0:
		case 1:
		case 2:
			if (entry->size > 0) {
				ModelNode * data = (ModelNode *)&((FileSection *)((BYTE *)file + entry->offset))->first;
				RelocateModel((FileSection *)((BYTE *)file + entry->offset), data);
				this->progress.models[i] = new CModel;
				this->progress.models[i]->flags &= ~0x40;
				this->progress.models[i]->flags |= 0x40;
				this->progress.models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				this->progress.models[i]->flags &= ~1;
				this->progress.models[i]->flags &= ~8;
			} else {
				this->progress.models[i] = NULL;
			}
			break;
		case 3: {
			UINT size = entry->size;
			if (size > 0) {
				this->progress.motion = (Motion *)operator new(size);
				memcpy(this->progress.motion, (BYTE *)file + entry->offset, size);
				RelocateMotion(this->progress.motion);
			} else {
				this->progress.motion = NULL;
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
		if (this->progress.read != 0) {
			return TRUE;
		}
		wsprintf(path, "A:\\Media\\Progress\\Progress.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->progressBuf)) {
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
		this->progress.read = 1;
		return TRUE;
	}
	return FALSE;
}
