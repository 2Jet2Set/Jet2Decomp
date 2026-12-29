/* JSRF Decompilation: JSRF/Files/ProgressFileLoaders.cpp
The Progress file of FileManager (A:\Media\Progress\Progress.dat: three models and a motion), and the file
types 27 and 28, which have nothing to read.
*/

#include <string.h>
#include "ProgressFileLoaders.hpp"

// Address: 0x00033800
// Status: matching
// Symbol: ?initEmptyFile@FileManager@@QAEHI@Z
// The file types 27 and 28 have nothing to read, and nothing queues them: their reader is never done.
BOOL FileManager::initEmptyFile(UINT id) {
	return TRUE;
}

// Address: 0x00033810
// Status: matching
BOOL FileManager::CheckFile27(UINT id) {
	return this->file27.done;
}

// Address: 0x00033820
// Status: matching
IndexedFile * FileManager::GetFile27(UINT id, UINT y, UINT z) {
	if (this->file27.done) {
		return &this->file27;
	}
	return NULL;
}

// Address: 0x00033840
// Status: matching
BOOL FileManager::CheckFile28(UINT id) {
	return this->file28.done;
}

// Address: 0x00033850
// Status: matching
IndexedFile * FileManager::GetFile28(UINT id, UINT y, UINT z) {
	if (this->file28.done) {
		return &this->file28;
	}
	return NULL;
}

// The steps of readProgress, in progressReadStatus
enum eREADPROGRESSPROGRESS {
	eREADPROGRESSPROGRESS_READ,
	eREADPROGRESSPROGRESS_PARSE,
	eREADPROGRESSPROGRESS_DONE
};

// Address: 0x00033870
// Status: matching
BOOL FileManager::initProgress(UINT id) {
	this->progressReadStatus = eREADPROGRESSPROGRESS_READ;
	return TRUE;
}

// Address: 0x00033890
// Status: matching
BOOL FileManager::checkProgress(UINT id) {
	return this->progress.read;
}

// Address: 0x000338A0
// Status: matching
// The three models and the motion, once read.
ProgressFile * FileManager::getProgress(UINT id, UINT y, UINT z) {
	if (this->progress.read != 0) {
		return &this->progress;
	}
	return NULL;
}

// Address: 0x000338C0
// Status: matching
// Deletes the motion and the models.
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
// Builds the objects of Progress.dat: a model from each of the sections 0 to 2, and a copy of the section 3
// with its offsets relocated. An empty section leaves NULL.
void FileManager::BuildProgressModels(FileSection * file) {
	FileSectionEntry * next = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * entry = next;
		next = NEXT_ENTRY(file, entry);
		switch (i) {
		case 0:
		case 1:
		case 2:
			if (entry->size > 0) {
				ModelNode * data = (ModelNode *)&(SECTION_DATA(FileSection, file, entry))->first;
				RelocateModel(SECTION_DATA(FileSection, file, entry), data);
				this->progress.models[i] = new CModel;
				SET_MODEL_FLAG(this->progress.models[i], eMODELFLAG_PLAINSHADERS, TRUE);
				this->progress.models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				SET_MODEL_FLAG(this->progress.models[i], eMODELFLAG_LIT, FALSE);
				SET_MODEL_FLAG(this->progress.models[i], eMODELFLAG_CULLED, FALSE);
			} else {
				this->progress.models[i] = NULL;
			}
			break;
		case 3: {
			UINT size = entry->size;
			if (size > 0) {
				this->progress.motion = (Motion *)operator new(size);
				memcpy(this->progress.motion, SECTION_DATA(void, file, entry), size);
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
BOOL FileManager::readProgress() {
	char path[256];
	switch (this->progressReadStatus) {
	case eREADPROGRESSPROGRESS_READ:
		if (this->progress.read != 0) {
			return TRUE;
		}
		wsprintf(path, "A:\\Media\\Progress\\Progress.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->progressBuf)) {
			return FALSE;
		}
		this->progressReadStatus = eREADPROGRESSPROGRESS_PARSE;
	case eREADPROGRESSPROGRESS_PARSE:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildProgressModels(this->progressBuf);
		VirtualFree(this->progressBuf, 0, MEM_RELEASE);
		this->progressBuf = NULL;
		this->progressReadStatus = eREADPROGRESSPROGRESS_DONE;
	case eREADPROGRESSPROGRESS_DONE:
		this->progress.read = 1;
		return TRUE;
	}
	return FALSE;
}
