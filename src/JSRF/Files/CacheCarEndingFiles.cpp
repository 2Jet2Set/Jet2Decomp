/* JSRF Decompilation: JSRF/Files/CacheCarEndingFiles.cpp
FileManager's cache table reader and the car and ending file readers.
*/

#include <string.h>
#include "FileTypeReaders.hpp"
#include "../Event/ActSequence.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Musashi.hpp"

// The steps of readCacheTableEntry, in cacheTableEntryReadState
enum eREADCACHETABLEENTRYPROGRESS {
	eREADCACHETABLEENTRYPROGRESS_READ,
	eREADCACHETABLEENTRYPROGRESS_WAIT,
	eREADCACHETABLEENTRYPROGRESS_DONE,
	eREADCACHETABLEENTRYPROGRESS_FAILED
};

// Address: 0x00026170
// Status: matching
BOOL FileManager::readCacheTableEntry() {
	switch (this->cacheTableEntryReadState) {
	case eREADCACHETABLEENTRYPROGRESS_READ:
		this->cacheTableEntryReadState = this->BeginReadFromPath((char *)this->currentFileId, &this->cacheTableEntryBuf)
			? eREADCACHETABLEENTRYPROGRESS_WAIT : eREADCACHETABLEENTRYPROGRESS_FAILED;
	case eREADCACHETABLEENTRYPROGRESS_WAIT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->cacheTableEntryReadDone = TRUE;
		this->cacheTableEntryReadState = eREADCACHETABLEENTRYPROGRESS_DONE;
		return TRUE;
	case eREADCACHETABLEENTRYPROGRESS_DONE:
		return TRUE;
	case eREADCACHETABLEENTRYPROGRESS_FAILED:
		freeCurrentFile();
		this->cacheTableEntryReadDone = TRUE;
		return TRUE;
	default:
		return FALSE;
	}
}

// Address: 0x00026200
// Status: matching
BOOL FileManager::checkCacheTableEntry(char * id) {
	return this->cacheTableEntryReadDone;
}

// Address: 0x00026210
// Status: matching
void * FileManager::getCacheTableEntry(char * id, UINT y, UINT z) {
	if (this->cacheTableEntryReadDone != 0) {
		return this->cacheTableEntryBuf;
	}
	return NULL;
}

// Address: 0x00026230
// Status: matching
BOOL FileManager::initCacheTableEntry(char * path) {
	this->cacheTableEntryReadDone = 0;
	this->cacheTableEntryReadState = eREADCACHETABLEENTRYPROGRESS_READ;
	if (this->cacheTableEntryBuf != NULL) {
		VirtualFree(this->cacheTableEntryBuf, 0, MEM_RELEASE);
		this->cacheTableEntryBuf = NULL;
	}
	return TRUE;
}

// Address: 0x00026280
// Status: matching
void FileManager::freeCacheTableEntry(UINT id) {
	if (this->cacheTableEntryBuf != NULL) {
		VirtualFree(this->cacheTableEntryBuf, 0, MEM_RELEASE);
		this->cacheTableEntryBuf = NULL;
	}
}

// The steps of readCacheTable and readDmCacheTable, in cacheTableReadState and dmCacheTableReadState
enum eREADCACHETABLEPROGRESS {
	eREADCACHETABLEPROGRESS_READ,
	eREADCACHETABLEPROGRESS_PARSE,
	eREADCACHETABLEPROGRESS_FAILED
};

// Address: 0x000262B0
// Status: matching
// Reads Cache<id>.tbl and turns its offsets into pointers.
BOOL FileManager::readCacheTable() {
	char pathBuf[260];
	switch (this->cacheTableReadState) {
	case eREADCACHETABLEPROGRESS_FAILED:
		freeCurrentFile();
		this->cacheTableRead = TRUE;
		return FALSE;
	case eREADCACHETABLEPROGRESS_READ:
		wsprintf(pathBuf, "D:\\Media\\Cache\\Cache%02d.tbl", this->cacheTableId);
		if (this->BeginReadFromPath(pathBuf, (void **)&this->cacheTableFileBuf)) {
			this->cacheTableReadState = eREADCACHETABLEPROGRESS_PARSE;
		} else {
			this->cacheTableReadState = eREADCACHETABLEPROGRESS_FAILED;
			return FALSE;
		}
	case eREADCACHETABLEPROGRESS_PARSE:
		if (!this->FinishRead()) {
			return FALSE;
		}
		SCacheTable * fbuf = this->cacheTableFileBuf;
		fbuf->paths = (char **)((int)fbuf->paths + (int)fbuf);
		for (UINT i = 0; i < this->cacheTableFileBuf->count; i++) {
			UINT * path = (UINT *)&this->cacheTableFileBuf->paths[i];
			*path = *path + (UINT)fbuf;
		}
		this->cacheTableRead = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00026390
// Status: matching
BOOL FileManager::checkCacheTable(int id) {
	return this->cacheTableRead;
}

// Address: 0x000263A0
// Status: matching
SCacheTable * FileManager::getCacheTable(int id, UINT y, UINT z) {
	if (this->cacheTableRead != 0) {
		return this->cacheTableFileBuf;
	}
	return NULL;
}

// Address: 0x000263C0
// Status: matching
// Reads DmCache<id>.tbl the same way.
BOOL FileManager::readDmCacheTable() {
	char pathBuf[260];
	switch (this->dmCacheTableReadState) {
	case eREADCACHETABLEPROGRESS_FAILED:
		freeCurrentFile();
		this->dmCacheTableRead = TRUE;
		return FALSE;
	case eREADCACHETABLEPROGRESS_READ:
		wsprintf(pathBuf, "D:\\Media\\Cache\\DmCache%02d.tbl", this->dmCacheTableId);
		if (this->BeginReadFromPath(pathBuf, (void **)&this->dmCacheTableBuffer)) {
			this->dmCacheTableReadState = eREADCACHETABLEPROGRESS_PARSE;
		} else {
			this->dmCacheTableReadState = eREADCACHETABLEPROGRESS_FAILED;
			return FALSE;
		}
	case eREADCACHETABLEPROGRESS_PARSE:
		if (!this->FinishRead()) {
			return FALSE;
		}
		SCacheTable * fbuf = this->dmCacheTableBuffer;
		fbuf->paths = (char **)((int)fbuf->paths + (int)fbuf);
		for (UINT i = 0; i < this->dmCacheTableBuffer->count; i++) {
			UINT * path = (UINT *)&this->dmCacheTableBuffer->paths[i];
			*path = *path + (UINT)fbuf;
		}
		this->dmCacheTableRead = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x000264A0
// Status: matching
BOOL FileManager::checkDmCacheTable(UINT id) {
	return this->dmCacheTableRead;
}

// Address: 0x000264B0
// Status: matching
SCacheTable * FileManager::getDmCacheTable(UINT id, UINT y, UINT z) {
	if (this->dmCacheTableRead != 0) {
		return this->dmCacheTableBuffer;
	}
	return NULL;
}

// Address: 0x000264D0
// Status: matching
BOOL FileManager::initCacheTable(int id) {
	if (this->cacheTableFileBuf != NULL) {
		VirtualFree(this->cacheTableFileBuf, 0, MEM_RELEASE);
		this->cacheTableFileBuf = NULL;
	}
	this->cacheTableId = id;
	this->cacheTableReadState = eREADCACHETABLEPROGRESS_READ;
	this->cacheTableRead = FALSE;
	return TRUE;
}

// Address: 0x00026520
// Status: matching
void FileManager::freeCacheTable(UINT id) {
	if (this->cacheTableFileBuf != NULL) {
		VirtualFree(this->cacheTableFileBuf, 0, MEM_RELEASE);
		this->cacheTableFileBuf = NULL;
	}
}

// Address: 0x00026550
// Status: matching
BOOL FileManager::initDmCacheTable(int id) {
	if (this->dmCacheTableBuffer != NULL) {
		VirtualFree(this->dmCacheTableBuffer, 0, MEM_RELEASE);
		this->dmCacheTableBuffer = NULL;
	}
	this->dmCacheTableId = id;
	this->dmCacheTableReadState = eREADCACHETABLEPROGRESS_READ;
	this->dmCacheTableRead = FALSE;
	return TRUE;
}

// Address: 0x000265A0
// Status: matching
void FileManager::freeDmCacheTable(int id) {
	if (this->dmCacheTableBuffer != NULL) {
		VirtualFree(this->dmCacheTableBuffer, 0, MEM_RELEASE);
		this->dmCacheTableBuffer = NULL;
	}
}

// The steps of readCarObj, in CarObjectReader::state. A section of the file takes three:
// START goes on to OPEN, which makes the table that FILL fills.
enum eREADCAROBJPROGRESS {
	eREADCAROBJPROGRESS_CHECKLOADED,
	eREADCAROBJPROGRESS_READBIN,
	eREADCAROBJPROGRESS_WAITBIN,
	eREADCAROBJPROGRESS_KEEPBIN,
	eREADCAROBJPROGRESS_STARTTRACKS,
	eREADCAROBJPROGRESS_OPENTRACKS,
	eREADCAROBJPROGRESS_FILLTRACKS,
	eREADCAROBJPROGRESS_STARTPARTTEXTURES1,
	eREADCAROBJPROGRESS_OPENPARTTEXTURES1,
	eREADCAROBJPROGRESS_FILLPARTTEXTURES1,
	eREADCAROBJPROGRESS_STARTPARTTEXTURES2,
	eREADCAROBJPROGRESS_OPENPARTTEXTURES2,
	eREADCAROBJPROGRESS_FILLPARTTEXTURES2,
	eREADCAROBJPROGRESS_STARTCOLLIDERS     = 0x10,
	eREADCAROBJPROGRESS_OPENCOLLIDERS,
	eREADCAROBJPROGRESS_FILLCOLLIDERS,
	eREADCAROBJPROGRESS_STARTTAGS,
	eREADCAROBJPROGRESS_OPENTAGS,
	eREADCAROBJPROGRESS_FILLTAGS,
	eREADCAROBJPROGRESS_STARTRECORDTABLES,
	eREADCAROBJPROGRESS_OPENRECORDTABLES,
	eREADCAROBJPROGRESS_FILLRECORDTABLES,
	eREADCAROBJPROGRESS_STARTBOXPARTS,
	eREADCAROBJPROGRESS_OPENBOXPARTS,
	eREADCAROBJPROGRESS_FILLBOXPARTS,
	eREADCAROBJPROGRESS_READDAT,
	eREADCAROBJPROGRESS_WAITDAT,
	eREADCAROBJPROGRESS_STARTTEXTURES1     = 0x1F,
	eREADCAROBJPROGRESS_OPENTEXTURES1,
	eREADCAROBJPROGRESS_FILLTEXTURES1,
	eREADCAROBJPROGRESS_STARTTEXTURES2,
	eREADCAROBJPROGRESS_OPENTEXTURES2,
	eREADCAROBJPROGRESS_FILLTEXTURES2,
	eREADCAROBJPROGRESS_STARTMODELS1,
	eREADCAROBJPROGRESS_OPENMODELS1,
	eREADCAROBJPROGRESS_FILLMODELS1,
	eREADCAROBJPROGRESS_STARTMODELS2,
	eREADCAROBJPROGRESS_OPENMODELS2,
	eREADCAROBJPROGRESS_FILLMODELS2,
	eREADCAROBJPROGRESS_ADDTOLINKEDLIST,
	eREADCAROBJPROGRESS_DONE
};

// Address: 0x000265D0
// Status: matching
BOOL FileManager::initCarObj(UINT id) {
	CarObjectReader * reader = &this->carObjects;
	reader->state = eREADCAROBJPROGRESS_CHECKLOADED;
	reader->pending = TRUE;
	reader->id = id;
	return TRUE;
}

// Address: 0x00026600
// Status: matching
BOOL FileManager::checkCarObj(UINT id) {
	CarObjectReader * reader = &this->carObjects;
	CarObject * obj = reader->list;
	while (obj != NULL) {
		if (obj->id == id) {
			return TRUE;
		}
		obj = obj->next;
	}
	return FALSE;
}

// Address: 0x00026630
// Status: matching
// The entries of the car object: y selects the table (0 to 8), z the entry,
// numbered from id * 0x400 (except in table 7).
void * FileManager::getCarObj(UINT id, UINT y, UINT z) {
	CarObjectReader * reader = &this->carObjects;
	CarObject * obj = reader->list;
	while (obj != NULL) {
		if (obj->id == id) {
			break;
		}
		obj = obj->next;
	}
	if (obj == NULL) {
		return NULL;
	}
	switch (y) {
	case eCAROBJDATA_TRACK:
		z -= id * 0x400;
		if (z >= obj->trackCount) return NULL;
		return obj->tracks[z];
	case eCAROBJDATA_TEXTURE:
		z -= id * 0x400;
		if (z >= obj->textures1Count) return NULL;
		return (void *)obj->textures1[z];
	case 4:
		z -= id * 0x400;
		if (z >= obj->table4Count) return NULL;
		return obj->table4[z];
	case eCAROBJDATA_MODEL1:
		z -= id * 0x400;
		if (z >= obj->models1Count) return NULL;
		return obj->models1[z];
	case eCAROBJDATA_MODEL2:
		z -= id * 0x400;
		if (z >= obj->models2Count) return NULL;
		return obj->models2[z];
	case eCAROBJDATA_COLLISIONTREE:
		z -= id * 0x400;
		if (z >= obj->colliderCount) return NULL;
		return obj->colliders[z];
	case eCAROBJDATA_TAG:
		z -= id * 0x400;
		if (z >= obj->tagCount) return NULL;
		return obj->tags[z];
	case eCAROBJDATA_RECORDS:
		if (z >= obj->recordTableCount) return NULL;
		return obj->recordTables[z];
	case eCAROBJDATA_BOXPART:
		z -= id * 0x400;
		if (z >= obj->boxPartCount) return NULL;
		return obj->boxParts[z];
	}
	return NULL;
}

// Address: 0x00026780
// Status: matching
// Reads CarObj<id>.bin and .dat, one step a call: every section becomes a table of the car object. The models
// of the .dat take their part textures from the sections 1 and 2 of the .bin. The loop over a section always
// ends in the call that opens it, so section and entry are never used unset.
BOOL FileManager::readCarObj() {
	CarObjectReader & reader = this->carObjects;
	char binPath[256];
	char datPath[256];
	FileSectionEntry * entry;
	FileSection * section;
	ModelNode * data;
	UINT i;
	CarObject * obj;
	switch (reader.state) {
	case eREADCAROBJPROGRESS_CHECKLOADED:
		for (obj = reader.list; obj != NULL; obj = obj->next) {
			if (obj->id == reader.id) {
				reader.state = eREADCAROBJPROGRESS_DONE;
				return FALSE;
			}
		}
		reader.cur = new CarObject;
		memset(reader.cur, 0, sizeof(CarObject));
		reader.cur->id = reader.id;
		reader.state = eREADCAROBJPROGRESS_READBIN;
		break;
	case eREADCAROBJPROGRESS_READBIN:
		wsprintf(binPath, "D:\\Media\\StgObj\\CarObj%02d.bin", reader.cur->id);
		if (this->BeginReadFromPath(binPath, (void **)&reader.file)) {
			reader.state = eREADCAROBJPROGRESS_WAITBIN;
			goto binHeld;
		}
		break;
	case eREADCAROBJPROGRESS_WAITBIN:
	binHeld:
		if (this->FinishRead()) {
			RelocateSection(reader.file);
			reader.entry = &reader.file->first;
			reader.state = eREADCAROBJPROGRESS_STARTTRACKS;
		}
		break;
	case eREADCAROBJPROGRESS_STARTTRACKS:
		reader.state = eREADCAROBJPROGRESS_OPENTRACKS;
	case eREADCAROBJPROGRESS_OPENTRACKS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->tracks = new void *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLTRACKS;
	case eREADCAROBJPROGRESS_FILLTRACKS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->tracks[i] = (void *)entry->offset;
			} else {
				reader.cur->tracks[i] = NULL;
			}
			reader.cur->trackCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTPARTTEXTURES1;
		break;
	case eREADCAROBJPROGRESS_STARTPARTTEXTURES1:
		reader.state = eREADCAROBJPROGRESS_OPENPARTTEXTURES1;
	case eREADCAROBJPROGRESS_OPENPARTTEXTURES1:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->partTextures1 = new UINT *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLPARTTEXTURES1;
	case eREADCAROBJPROGRESS_FILLPARTTEXTURES1:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->partTextures1[i] = (UINT *)entry->offset;
			} else {
				reader.cur->partTextures1[i] = NULL;
			}
			reader.cur->partTextures1Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTPARTTEXTURES2;
		break;
	case eREADCAROBJPROGRESS_STARTPARTTEXTURES2:
		reader.state = eREADCAROBJPROGRESS_OPENPARTTEXTURES2;
	case eREADCAROBJPROGRESS_OPENPARTTEXTURES2:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->partTextures2 = new UINT *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLPARTTEXTURES2;
	case eREADCAROBJPROGRESS_FILLPARTTEXTURES2:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->partTextures2[i] = (UINT *)entry->offset;
			} else {
				reader.cur->partTextures2[i] = NULL;
			}
			reader.cur->partTextures2Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTCOLLIDERS;
		break;
	case eREADCAROBJPROGRESS_STARTCOLLIDERS:
		reader.state = eREADCAROBJPROGRESS_OPENCOLLIDERS;
	case eREADCAROBJPROGRESS_OPENCOLLIDERS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->colliders = new CollisionTreeNode *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLCOLLIDERS;
	case eREADCAROBJPROGRESS_FILLCOLLIDERS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->colliders[i] = (CollisionTreeNode *)entry->offset;
				g_collisionManager.RelocateTree(reader.cur->colliders[i], (int)reader.cur->colliders[i]);
			} else {
				reader.cur->colliders[i] = NULL;
			}
			reader.cur->colliderCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTTAGS;
		break;
	case eREADCAROBJPROGRESS_STARTTAGS:
		reader.state = eREADCAROBJPROGRESS_OPENTAGS;
	case eREADCAROBJPROGRESS_OPENTAGS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->tags = new TagData *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLTAGS;
	case eREADCAROBJPROGRESS_FILLTAGS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->tags[i] = (TagData *)entry->offset;
				RelocateTagRecord(reader.cur->tags[i]);
			} else {
				reader.cur->tags[i] = NULL;
			}
			reader.cur->tagCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTRECORDTABLES;
		break;
	case eREADCAROBJPROGRESS_STARTRECORDTABLES:
		reader.state = eREADCAROBJPROGRESS_OPENRECORDTABLES;
	case eREADCAROBJPROGRESS_OPENRECORDTABLES:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->recordTables = new void *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLRECORDTABLES;
	case eREADCAROBJPROGRESS_FILLRECORDTABLES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->recordTables[i] = (void *)entry->offset;
			} else {
				reader.cur->recordTables[i] = NULL;
			}
			reader.cur->recordTableCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTBOXPARTS;
		break;
	case eREADCAROBJPROGRESS_STARTBOXPARTS:
		reader.state = eREADCAROBJPROGRESS_OPENBOXPARTS;
	case eREADCAROBJPROGRESS_OPENBOXPARTS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->boxParts = new void *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLBOXPARTS;
	case eREADCAROBJPROGRESS_FILLBOXPARTS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->boxParts[i] = (void *)entry->offset;
			} else {
				reader.cur->boxParts[i] = NULL;
			}
			reader.cur->boxPartCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_KEEPBIN;
		break;
	case eREADCAROBJPROGRESS_KEEPBIN:
		reader.cur->bin = reader.file;
		reader.file = NULL;
		reader.state = eREADCAROBJPROGRESS_READDAT;
	case eREADCAROBJPROGRESS_READDAT:
		wsprintf(datPath, "D:\\Media\\StgObj\\CarObj%02d.dat", reader.cur->id);
		if (this->BeginReadFromPath(datPath, (void **)&reader.file)) {
			reader.state = eREADCAROBJPROGRESS_WAITDAT;
			goto datHeld;
		}
		break;
	case eREADCAROBJPROGRESS_WAITDAT:
	datHeld:
		if (this->FinishRead()) {
			RelocateSection(reader.file);
			reader.entry = &reader.file->first;
			reader.state = eREADCAROBJPROGRESS_STARTTEXTURES1;
		}
		break;
	case eREADCAROBJPROGRESS_STARTTEXTURES1:
		reader.state = eREADCAROBJPROGRESS_OPENTEXTURES1;
	case eREADCAROBJPROGRESS_OPENTEXTURES1:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->textures1 = new DWORD[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLTEXTURES1;
	case eREADCAROBJPROGRESS_FILLTEXTURES1:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->textures1[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				reader.cur->textures1[i] = 0;
			}
			reader.cur->textures1Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTTEXTURES2;
		break;
	case eREADCAROBJPROGRESS_STARTTEXTURES2:
		reader.state = eREADCAROBJPROGRESS_OPENTEXTURES2;
	case eREADCAROBJPROGRESS_OPENTEXTURES2:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->textures2 = new DWORD[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLTEXTURES2;
	case eREADCAROBJPROGRESS_FILLTEXTURES2:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->textures2[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				reader.cur->textures2[i] = 0;
			}
			reader.cur->textures2Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTMODELS1;
		break;
	case eREADCAROBJPROGRESS_STARTMODELS1:
		reader.state = eREADCAROBJPROGRESS_OPENMODELS1;
	case eREADCAROBJPROGRESS_OPENMODELS1:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->models1 = new CModel *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLMODELS1;
	case eREADCAROBJPROGRESS_FILLMODELS1:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				data = (ModelNode *)(entry->offset + 0x10);
				RelocateModel((FileSection *)entry->offset, data);
				reader.cur->models1[i] = new CModel;
				SET_MODEL_FLAG(reader.cur->models1[i], eMODELFLAG_SKINNED, TRUE);
				reader.cur->models1[i]->shaderIndex = 2;
				reader.cur->models1[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				reader.cur->models1[i]->stage1Key = reader.cur->textures1[0];
				reader.cur->models1[i]->drawMode = eMODELDRAW_BYMATERIAL;
				reader.cur->models1[i]->partTextures = reader.cur->partTextures1[i];
			} else {
				reader.cur->models1[i] = NULL;
			}
			reader.cur->models1Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_STARTMODELS2;
		break;
	case eREADCAROBJPROGRESS_STARTMODELS2:
		reader.state = eREADCAROBJPROGRESS_OPENMODELS2;
	case eREADCAROBJPROGRESS_OPENMODELS2:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->models2 = new CModel *[section->count];
		reader.state = eREADCAROBJPROGRESS_FILLMODELS2;
	case eREADCAROBJPROGRESS_FILLMODELS2:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				data = (ModelNode *)(entry->offset + 0x10);
				RelocateModel((FileSection *)entry->offset, data);
				reader.cur->models2[i] = new CModel;
				reader.cur->models2[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				reader.cur->models2[i]->drawMode = eMODELDRAW_BYMATERIAL;
				reader.cur->models2[i]->partTextures = reader.cur->partTextures2[i];
			} else {
				reader.cur->models2[i] = NULL;
			}
			reader.cur->models2Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADCAROBJPROGRESS_ADDTOLINKEDLIST;
		break;
	case eREADCAROBJPROGRESS_ADDTOLINKEDLIST:
		reader.cur->ptrToNextOfPrev = reader.tail;
		*reader.tail = reader.cur;
		reader.tail = &reader.cur->next;
		reader.cur = NULL;
		virtualFree(reader.file);
		reader.file = NULL;
		reader.state = eREADCAROBJPROGRESS_DONE;
		break;
	case eREADCAROBJPROGRESS_DONE:
		reader.pending = FALSE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x000273C0
// Status: matching
// Frees the car object being read, with the buffer of the read, and then the one with the id from the list.
void FileManager::freeCarObj(UINT id) {
	CarObjectReader & reader = this->carObjects;
	UINT i;
	CarObject * obj;
	if (reader.cur != NULL) {
		if (reader.cur->boxParts != NULL) {
			delete[] reader.cur->boxParts;
			reader.cur->boxParts = NULL;
		}
		if (reader.cur->recordTables != NULL) {
			delete[] reader.cur->recordTables;
			reader.cur->recordTables = NULL;
		}
		if (reader.cur->tags != NULL) {
			delete[] reader.cur->tags;
			reader.cur->tags = NULL;
		}
		if (reader.cur->colliders != NULL) {
			delete[] reader.cur->colliders;
			reader.cur->colliders = NULL;
		}
		if (reader.cur->models2 != NULL) {
			for (i = 0; i < reader.cur->models2Count; i++) {
				if (reader.cur->models2[i] != NULL) {
					delete reader.cur->models2[i];
				}
			}
			delete[] reader.cur->models2;
			reader.cur->models2 = NULL;
		}
		if (reader.cur->models1 != NULL) {
			for (i = 0; i < reader.cur->models1Count; i++) {
				if (reader.cur->models1[i] != NULL) {
					delete reader.cur->models1[i];
				}
			}
			delete[] reader.cur->models1;
			reader.cur->models1 = NULL;
		}
		if (reader.cur->table4 != NULL) {
			delete[] reader.cur->table4;
			reader.cur->table4 = NULL;
		}
		if (reader.cur->partTextures2 != NULL) {
			delete[] reader.cur->partTextures2;
			reader.cur->partTextures2 = NULL;
		}
		if (reader.cur->partTextures1 != NULL) {
			delete[] reader.cur->partTextures1;
			reader.cur->partTextures1 = NULL;
		}
		if (reader.cur->textures2 != NULL) {
			for (i = 0; i < reader.cur->textures2Count; i++) {
				g_textureSlots.ReleaseTexture(reader.cur->textures2[i]);
			}
			delete[] reader.cur->textures2;
			reader.cur->textures2 = NULL;
		}
		if (reader.cur->textures1 != NULL) {
			for (i = 0; i < reader.cur->textures1Count; i++) {
				g_textureSlots.ReleaseTexture(reader.cur->textures1[i]);
			}
			delete[] reader.cur->textures1;
			reader.cur->textures1 = NULL;
		}
		if (reader.cur->tracks != NULL) {
			delete[] reader.cur->tracks;
			reader.cur->tracks = NULL;
		}
		if (reader.cur->bin != NULL) {
			VirtualFree(reader.cur->bin, 0, MEM_RELEASE);
			reader.cur->bin = NULL;
		}
		delete reader.cur;
		reader.cur = NULL;
		if (reader.file != NULL) {
			VirtualFree(reader.file, 0, MEM_RELEASE);
			reader.file = NULL;
		}
	}
	obj = reader.list;
	if (obj != NULL) {
		// a defect: obj is not stepped, so this never ends unless the first is the one; only one is ever loaded
		while (obj->id != id) {
		}
		if (obj->boxParts != NULL) {
			delete[] obj->boxParts;
			obj->boxParts = NULL;
		}
		if (obj->recordTables != NULL) {
			delete[] obj->recordTables;
			obj->recordTables = NULL;
		}
		if (obj->tags != NULL) {
			delete[] obj->tags;
			obj->tags = NULL;
		}
		if (obj->colliders != NULL) {
			delete[] obj->colliders;
			obj->colliders = NULL;
		}
		if (obj->models2 != NULL) {
			for (i = 0; i < obj->models2Count; i++) {
				if (obj->models2[i] != NULL) {
					delete obj->models2[i];
				}
			}
			delete[] obj->models2;
			obj->models2 = NULL;
		}
		if (obj->models1 != NULL) {
			for (i = 0; i < obj->models1Count; i++) {
				if (obj->models1[i] != NULL) {
					delete obj->models1[i];
				}
			}
			delete[] obj->models1;
			obj->models1 = NULL;
		}
		if (obj->table4 != NULL) {
			delete[] obj->table4;
			obj->table4 = NULL;
		}
		if (obj->partTextures2 != NULL) {
			delete[] obj->partTextures2;
			obj->partTextures2 = NULL;
		}
		if (obj->partTextures1 != NULL) {
			delete[] obj->partTextures1;
			obj->partTextures1 = NULL;
		}
		if (obj->textures2 != NULL) {
			for (i = 0; i < obj->textures2Count; i++) {
				g_textureSlots.ReleaseTexture(obj->textures2[i]);
			}
			delete[] obj->textures2;
			obj->textures2 = NULL;
		}
		if (obj->textures1 != NULL) {
			for (i = 0; i < obj->textures1Count; i++) {
				g_textureSlots.ReleaseTexture(obj->textures1[i]);
			}
			delete[] obj->textures1;
			obj->textures1 = NULL;
		}
		if (obj->tracks != NULL) {
			delete[] obj->tracks;
			obj->tracks = NULL;
		}
		if (obj->bin != NULL) {
			VirtualFree(obj->bin, 0, MEM_RELEASE);
			obj->bin = NULL;
		}
		*obj->ptrToNextOfPrev = obj->next;
		if (obj->next != NULL) {
			obj->next->ptrToNextOfPrev = obj->ptrToNextOfPrev;
		} else {
			reader.tail = obj->ptrToNextOfPrev;
		}
		delete obj;
	}
}


// The steps of readEnding, in endingState
enum eREADENDINGPROGRESS {
	eREADENDINGPROGRESS_READPLAYDEMO,
	eREADENDINGPROGRESS_PARSEPLAYDEMO,
	eREADENDINGPROGRESS_READTEXTURES,
	eREADENDINGPROGRESS_PARSETEXTURES,
	eREADENDINGPROGRESS_DONE
};

// Address: 0x00027860
// Status: matching
BOOL FileManager::initEnding(UINT id) {
	this->endingState = eREADENDINGPROGRESS_READPLAYDEMO;
	for (UINT i = 0; i < 5; i++) {
		this->ending.textures[i] = 0;
	}
	this->ending.read = FALSE;
	return TRUE;
}

// Address: 0x000278A0
// Status: matching
BOOL FileManager::checkEnding(UINT id) {
	return this->ending.read;
}

// Address: 0x000278B0
// Status: matching
// y selects what is returned: the pointer to the texture file (0), the header
// of playdemo01.dat (1) or a texture handle (2, entry z).
void * FileManager::getEnding(UINT id, UINT y, UINT z) {
	if (this->ending.read != 0) {
		switch (y) {
		case eENDINGDATA_FILE:
			return &this->ending;
		case eENDINGDATA_DEMO:
			return &this->endingDemo;
		case eENDINGDATA_TEXTURE:
			return (void *)this->ending.textures[z];
		}
	}
	return NULL;
}

// Address: 0x000278F0
// Status: matching
// Makes the texture handles of tex_xxx.dat: one for each entry that has data.
void FileManager::MakeEndingTextures(FileSection * file) {
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		DWORD * out = this->ending.textures;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x00027950
// Status: matching
// Keeps the header of playdemo01.dat and relocates the pointers of its entries
// (offsets from the start of the file).
void FileManager::KeepEndingPlayDemo(DemoFile * file) {
	this->endingDemo.count = file->count;
	this->endingDemo.missionCode = file->missionCode;
	this->endingDemo.charIds[0] = file->charIds[0];
	this->endingDemo.charIds[1] = file->charIds[1];
	this->endingDemo.charIds[2] = file->charIds[2];
	this->endingDemo.charIds[3] = file->charIds[3];
	this->endingDemo.entries = file->entries;
	for (UINT i = 0; i < this->endingDemo.count; i++) {
		for (UINT k = 0; k < 4; k++) {
			if (this->endingDemo.entries[i].players[k] != NULL) {
				this->endingDemo.entries[i].players[k] = (PlayerStart *)((BYTE *)this->endingDemo.entries[i].players[k] + (UINT)file);
				this->endingDemo.entries[i].players[k]->inputRecord = (DWORD *)(this->endingDemo.entries[i].players[k] + 1);
			}
		}
		if (this->endingDemo.entries[i].cameras != NULL) {
			this->endingDemo.entries[i].cameras = (DemoCamEntry *)((BYTE *)this->endingDemo.entries[i].cameras + (UINT)file);
			for (UINT t = 0; t < this->endingDemo.entries[i].cameraCount; t++) {
				if (this->endingDemo.entries[i].cameras[t].keys != NULL) {
					this->endingDemo.entries[i].cameras[t].keys = (CameraAnim *)((BYTE *)this->endingDemo.entries[i].cameras[t].keys + (UINT)file);
					RelocateCameraMotion(this->endingDemo.entries[i].cameras[t].keys);
				}
			}
		}
	}
}

// Address: 0x00027B00
// Status: matching
// Reads the ending files: playdemo01.dat, then the texture file of the
// language. The language switch has no default: the path is then unset.
BOOL FileManager::readEnding() {
	char path[256];
	switch (this->endingState) {
	case eREADENDINGPROGRESS_READPLAYDEMO:
		wsprintf(path, "A:\\Media\\Ending\\playdemo01.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->endingDemo.file)) {
			return FALSE;
		}
		this->endingState = eREADENDINGPROGRESS_PARSEPLAYDEMO;
	case eREADENDINGPROGRESS_PARSEPLAYDEMO:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->KeepEndingPlayDemo(this->endingDemo.file);
		this->endingState = eREADENDINGPROGRESS_READTEXTURES;
	case eREADENDINGPROGRESS_READTEXTURES:
		switch (g_Language.Get()) {
		case eLANGUAGE_JA:
			wsprintf(path, "A:\\Media\\Ending\\tex_Jpn.dat");
			break;
		case eLANGUAGE_EN:
			wsprintf(path, "A:\\Media\\Ending\\tex_Eng.dat");
			break;
		case eLANGUAGE_FR:
			wsprintf(path, "A:\\Media\\Ending\\tex_Frn.dat");
			break;
		case eLANGUAGE_DE:
			wsprintf(path, "A:\\Media\\Ending\\tex_Ger.dat");
			break;
		case eLANGUAGE_ES:
			wsprintf(path, "A:\\Media\\Ending\\tex_Spa.dat");
			break;
		}
		if (!this->BeginReadFromPath(path, (void **)&this->ending.texFile)) {
			return FALSE;
		}
		this->endingState = eREADENDINGPROGRESS_PARSETEXTURES;
	case eREADENDINGPROGRESS_PARSETEXTURES:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->MakeEndingTextures(this->ending.texFile);
		VirtualFree(this->ending.texFile, 0, MEM_RELEASE);
		this->endingState = eREADENDINGPROGRESS_DONE;
	case eREADENDINGPROGRESS_DONE:
		this->ending.read = TRUE;
		return TRUE;
	default:
		return FALSE;
	}
}



// Address: 0x00027C70
// Status: matching
// Frees the ending files.
void FileManager::freeEnding(UINT id) {
	if (this->endingDemo.file != NULL) {
		VirtualFree(this->endingDemo.file, 0, MEM_RELEASE);
		this->endingDemo.file = NULL;
	}
	for (UINT i = 0; i < 5; i++) {
		if (this->ending.textures[i] != 0) {
			g_textureSlots.ReleaseTexture(this->ending.textures[i]);
			this->ending.textures[i] = 0;
		}
	}
	this->ending.read = FALSE;
}

