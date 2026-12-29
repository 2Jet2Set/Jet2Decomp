/* JSRF Decompilation: JSRF/Menu/SaveMenu.cpp
CSaveMenu: its constructor and destructor, the slots and the save file.
*/

#include <string.h>
#include "../Mission/RacePathManager.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Input/PadHost.hpp"

extern UINT g_objectCount;

// The vertex shader contexts of CMusashi used by the model drawing code

// Address: 0x00067850
// Status: matching
int CSaveMenu::GetHeaderIndex(int item) {
	return g_saveMenuHeaderIndices[item];
}

// Address: 0x00067860
// Status: matching
void CSaveMenu::SetSlotsUsed(int source) {
	SaveFile * data = this->m_lpvSaveData;
	switch (source) {
	case SOURCE_NEW:
		for (int i = 0; i < 3; i++) {
			this->slots[i].used = FALSE;
		}
		break;
	case SOURCE_FILE:
		this->slots[0].used = data->slots[0].used;
		this->slots[1].used = data->slots[1].used;
		this->slots[2].used = data->slots[2].used;
		break;
	}
}

// Address: 0x000678B0
// Status: matching
BOOL CSaveMenu::Save() {
	return g_XboxSaveManager.SaveGame('U', this->m_lpvSaveData, (DWORD)g_saveFileName) != FALSE;
}

// Address: 0x000678D0
// Status: matching
BOOL CSaveMenu::RecordSlot(int slot) {
	SaveFile * data = this->m_lpvSaveData;
	SSaveDescription desc;
	g_SaveData.Encode(this->slotData[slot]);
	data->slots[slot].used = TRUE;
	g_SaveData.GetSaveDescription(&desc);
	data->slots[slot].chapter = desc.m_dwChapter;
	data->slots[slot].playtime = desc.m_dwPlaytimeSeconds;
	return TRUE;
}

// Address: 0x00067940
// Status: matching
BOOL CSaveMenu::LoadSlot(UINT slot) {
	return g_SaveData.Decode(this->slotData[slot]) != FALSE;
}

// Address: 0x00067960
// Status: matching
SaveSlot * CSaveMenu::GetSlots() {
	if (this->m_lpvSaveData != NULL) {
		return this->m_lpvSaveData->slots;
	}
	return NULL;
}

// Address: 0x00067B60
// Status: matching
CSaveMenu::CSaveMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode, SXboxSaveInfoHeader * headers) :
	CDrawBase(lpParent, ActID, ActFlag) {
	g_lpActMan->SetGlobal(eGLOBAL_GAMELOADED, 0);
	this->mode = mode;
	if (headers != NULL) {
		memcpy(this->headers, headers, sizeof(this->headers));
	} else {
		g_XboxSaveManager.ReadSaveHeaders(this->headers);
	}
	this->inputEnabled = TRUE;
	this->unused_0x338 = -1;
	this->m_lpvSaveData = NULL;
	this->slots[0].used = FALSE;
	this->slots[1].used = FALSE;
	this->slots[2].used = FALSE;
	this->state = STATE_NEW;
	this->counter = 0;
	memset(this->lists, 0, sizeof(this->lists));
	this->menus = (SaveMenuList *)operator new(3 * sizeof(SaveMenuList));
	InitMenus();
	this->lists[eSAVEMENU_MEDIA] = (SaveMenuItem *)operator new(this->menus[eSAVEMENU_MEDIA].count * sizeof(SaveMenuItem));
	if (this->lists[eSAVEMENU_MEDIA] != NULL) {
		memcpy(this->lists[eSAVEMENU_MEDIA], g_saveMenuItemTemplate, sizeof(g_saveMenuItemTemplate));
		switch (this->mode) {
		case eSAVEMODE_LOAD:
			if (this->headers[8].signState > 0) {
				this->lists[eSAVEMENU_MEDIA][0].enabled = TRUE;
			}
			break;
		case eSAVEMODE_SAVE:
			if (this->headers[8].spaceAvailable == TRUE || this->headers[8].signState > 0) {
				this->lists[eSAVEMENU_MEDIA][0].enabled = TRUE;
			}
			break;
		}
	}
	this->lists[eSAVEMENU_SLOTS] = (SaveMenuItem *)operator new(this->menus[eSAVEMENU_SLOTS].count * sizeof(SaveMenuItem));
	this->menus[eSAVEMENU_MEDIA].cursor = 0;
	this->current = eSAVEMENU_SLOTS;
	this->menus[eSAVEMENU_SLOTS].cursor = 0;
	if (this->headers[g_saveMenuHeaderIndices[0]].signState > 0) {
		this->noSaveFile = 0;
		AllocSaveFile(SOURCE_FILE);
	} else {
		this->noSaveFile = 1;
		SetSlotsUsed(SOURCE_NEW);
	}
	FillSlotMenu(this->noSaveFile);
	if (this->mode == eSAVEMODE_LOAD) {
		while (this->lists[eSAVEMENU_SLOTS][this->menus[this->current].cursor].enabled == FALSE) {
			this->menus[this->current].cursor++;
		}
	}
	int i;
	for (i = 0; i < 10; i++) {
		this->repeat[i].count = 0;
		this->repeat[i].delay = 15;
	}
	this->repeat[eREPEAT_STICKUP].count = -1;
	this->repeat[eREPEAT_STICKDOWN].count = -1;
	for (i = 0; i < 3; i++) {
		this->children[i] = (eACTID)0;
	}
	ShowMenu(this->current, TRUE);
	LightSettings light;
	memset(&light, 0, sizeof(light));
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0;
	g_lightStack.SetBasePart(&light);
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
	this->m_dwZSort = 0x14;
}

// Address: 0x00067980
// Status: matching
CSaveMenu::~CSaveMenu() {
	if (this->menus != NULL) {
		operator delete(this->menus);
	}
	for (int i = 0; i < 3; i++) {
		if (this->lists[i] != NULL) {
			operator delete(this->lists[i]);
		}
	}
	if (this->m_lpvSaveData != NULL) {
		VirtualFree(this->m_lpvSaveData, 0, MEM_RELEASE);
	}
}

// Address: 0x00067A20
// Status: matching
SXboxSaveInfoHeader * CSaveMenu::GetHeader(int item) {
	return &this->headers[g_saveMenuHeaderIndices[item]];
}

// Address: 0x00067A40
// Status: matching
// Allocates the buffer of the save file anew, for the saved file or an empty one.
BOOL CSaveMenu::AllocSaveFile(int source) {
	DWORD size = g_SaveData.GetSaveDataSize();
	DWORD total = size * 3 + sizeof(SaveFile);
	if (this->m_lpvSaveData != NULL) {
		VirtualFree(this->m_lpvSaveData, 0, MEM_RELEASE);
	}
	int i;
	SaveFile * data = (SaveFile *)VirtualAlloc(NULL, total, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	this->m_lpvSaveData = data;
	if (data == NULL) {
		return FALSE;
	}
	switch (source) {
	case SOURCE_NEW:
		memset(data, 0, total);
		this->slotData[0] = (BYTE *)this->m_lpvSaveData + sizeof(SaveFile);
		for (i = 1; i < 3; i++) {
			this->slotData[i] = this->slotData[i - 1] + size;
		}
		data->magic[0] = 'J';
		data->magic[1] = 'S';
		data->magic[2] = 'R';
		data->magic[3] = 'F';
		for (i = 0; i < 3; i++) {
			data->slots[i].used = FALSE;
		}
		break;
	case SOURCE_FILE:
		if (!g_XboxSaveManager.LoadGame('U', data, (DWORD)g_saveFileName)) {
			return FALSE;
		}
		this->slotData[0] = (BYTE *)this->m_lpvSaveData + sizeof(SaveFile);
		for (i = 1; i < 3; i++) {
			this->slotData[i] = this->slotData[i - 1] + size;
		}
		SetSlotsUsed(SOURCE_FILE);
		break;
	}
	return TRUE;
}

// Address: 0x00067E70
// Status: matching
// CSaveMenu::`scalar_deleting_destructor', generated here.
