/* JSRF Decompilation: JSRF/Files/MarkDefaultFiles.cpp
The default mark files of FileManager (init, check, get, free and read), with their paths.
*/
#include "FileManager.hpp"
#include "../Core/CTextureSlots.hpp"

// Address: 0x001EDE40
char * g_markDefaultFileNames[4] = {
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS1.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM1.JTX"
};

// Address: 0x0002CFC0
// Status: matching
BOOL FileManager::initMarkDefault(UINT id) {
	this->markDefaultState = 0;
	this->markDefault.done = FALSE;
	this->markDefault.index = id;
	if (g_lpActMan->GetGlobal(eGLOBAL_MARKDEFAULTLOADED) != 0) {
		this->markDefault.done = TRUE;
		this->markDefaultState = 4;
	}
	return TRUE;
}

// Address: 0x0002D010
// Status: matching
BOOL FileManager::checkMarkDefault(UINT id) {
	return this->markDefault.done;
}

// Address: 0x0002D020
// Status: matching
IndexedFile * FileManager::getMarkDefault(UINT id, UINT y, UINT z) {
	if (this->markDefault.done != FALSE) return &this->markDefault;
	return NULL;
}

// Address: 0x0002D040
// Status: matching
void FileManager::freeMarkDefault(UINT id) {
	this->markDefault.done = FALSE;
	g_textureSlots.ReleaseTexture(eTEXTUREKEY_MARK1);
	g_textureSlots.ReleaseTexture(eTEXTUREKEY_MARK2);
	g_lpActMan->SetGlobal(eGLOBAL_MARKDEFAULTLOADED, 0);
}

// Address: 0x0002D080
// Status: matching
// Reads the two default texture files, one step a call.
BOOL FileManager::readMarkDefault() {
	char path[256];
	switch (this->markDefaultState) {
	case 0: {
		if (this->markDefault.index == 0) {
			wsprintf(path, g_markDefaultFileNames[0]);
		} else {
			wsprintf(path, g_markDefaultFileNames[2]);
		}
		if (!this->BeginReadFromPath(path, &this->markDefault.file)) {
			this->AbandonRead();
			this->markDefault.done = TRUE;
			return TRUE;
		}
		this->markDefaultState = 1;
	}
	case 1:
		if (this->FinishRead()) {
			g_textureSlots.LoadFixedKeyTexture(0, (int)this->markDefault.file);
			VirtualFree(this->markDefault.file, 0, MEM_RELEASE);
			this->markDefault.file = NULL;
			this->markDefaultState = 2;
		}
		break;
	case 2: {
		if (this->markDefault.index == 0) {
			wsprintf(path, g_markDefaultFileNames[1]);
		} else {
			wsprintf(path, g_markDefaultFileNames[3]);
		}
		if (this->BeginReadFromPath(path, &this->markDefault.file)) {
			this->markDefaultState = 3;
		} else {
			this->AbandonRead();
			this->markDefault.done = TRUE;
			return TRUE;
		}
	}
	case 3:
		if (this->FinishRead()) {
			g_textureSlots.LoadFixedKeyTexture(1, (int)this->markDefault.file);
			VirtualFree(this->markDefault.file, 0, MEM_RELEASE);
			this->markDefault.file = NULL;
			this->markDefaultState = 4;
			return FALSE;
		}
		break;
	case 4:
		g_lpActMan->SetGlobal(eGLOBAL_MARKDEFAULTLOADED, 1);
		this->markDefault.done = TRUE;
		return TRUE;
	}
	return FALSE;
}
