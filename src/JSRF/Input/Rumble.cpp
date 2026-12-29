/* JSRF Decompilation: JSRF/Input/Rumble.cpp
CRumble, CSaveMenu, GraphicsSettings, CMusashi and others, 0x00067030-0x0006A190.
*/

#include <string.h>
#include "../Mission/RacePathManager.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/dinput.h"

extern UINT g_objectCount;

// The vertex shader contexts of CMusashi used by the model drawing code

// Address: 0x00067030
// Status: matching
void CRumble::Start(UINT controller, int pattern, RumblePattern * custom) {
	if (g_SaveData.GetRumbleEnabled()) {
		if (controller == 4) {
			controller = g_activeController;
		}
		if (pattern != 3) {
			this->pattern[controller] = g_rumblePatterns[pattern];
			this->time[controller] = 0;
		} else {
			this->pattern[controller] = custom;
			this->time[controller] = 0;
		}
	}
}

// Address: 0x00067090
// Status: matching
// Motor speeds at the current time, interpolated between keys: left in the
// high word, right in the low word.
UINT CRumble::GetSpeeds(int controller) {
	RumblePattern * pattern = this->pattern[controller];
	USHORT left = 0;
	USHORT right = 0;
	RumbleKey * key = pattern->left;
	if (key != NULL) {
		while ((float)key[1].time < this->time[controller]) {
			key++;
		}
		float f = (this->time[controller] - key[0].time) / (int)(key[1].time - key[0].time);
		left = (int)((1.0f - f) * key[0].value + key[1].value * f);
	}
	key = pattern->right;
	if (key != NULL) {
		while ((float)key[1].time < this->time[controller]) {
			key++;
		}
		float f = (this->time[controller] - key[0].time) / (int)(key[1].time - key[0].time);
		right = (int)((1.0f - f) * key[0].value + key[1].value * f);
	}
	return ((UINT)left << 16) | right;
}

// Address: 0x000671D0
// Status: matching
void CRumble::Advance(int controllerIndex) {
	this->time[controllerIndex] += 1.0f;
	if (this->time[controllerIndex] >= this->pattern[controllerIndex]->length - 1.0f) {
		this->pattern[controllerIndex] = NULL;
		this->time[controllerIndex] = 0;
	}
}

// Address: 0x00067220
// Status: matching
void CRumble::Update(int controllerIndex, DWORD deviceIndex, IInputDevice * device) {
	if (this->pattern[controllerIndex] != NULL) {
		UINT speeds = GetSpeeds(controllerIndex);
		if (speeds != this->last[controllerIndex]) {
			DIPROPRANGE request;
			memset(&request, 0, sizeof(request));
			request.diph.dwSize = sizeof(request);
			request.diph.dwHeaderSize = sizeof(DIPROPHEADER);
			request.diph.dwObj = deviceIndex;
			request.diph.dwHow = DIPH_DEVICE;
			request.lMin = speeds >> 16;
			request.lMax = speeds & 0xFFFF;
			device->WriteProperty(g_rumbleProperty, &request.diph);
			this->last[controllerIndex] = speeds;
		}
		Advance(controllerIndex);
	} else if (this->last[controllerIndex] != 0) {
		DIPROPRANGE request;
		memset(&request, 0, sizeof(request));
		request.diph.dwSize = sizeof(request);
		request.diph.dwHeaderSize = sizeof(DIPROPHEADER);
		request.diph.dwObj = deviceIndex;
		request.diph.dwHow = DIPH_DEVICE;
		request.lMin = 0;
		request.lMax = 0;
		device->WriteProperty(g_rumbleProperty, &request.diph);
		this->last[controllerIndex] = 0;
	}
}

// Address: 0x00067310
// Status: matching
// Listed as CSaveMenu::DrawTreeDefault; it is slot 3 (DrawListDefault).
void CSaveMenu::DrawListDefault(unsigned) {
	D3DRECT viewport = { 0, 0, 640, 480 };
	g_pMGameGLInterface->SetDepthBias(0);
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x222, 0.5f, 4000.0f);
	g_lpActMan->DrawChildren();
}

// Address: 0x00067380
// Status: matching
int CSaveMenu::GetMenuCursor(int menu) {
	return this->menus[menu].cursor;
}

// Address: 0x000673A0
// Status: matching
BOOL CSaveMenu::IsItemEnabled(int menu, int item) {
	if (this->lists[menu] != NULL) {
		return this->lists[menu][item].enabled;
	}
	return FALSE;
}

// Address: 0x000673D0
// Status: matching
// Creates (create) or deletes the child action that shows menu `which`.
void CSaveMenu::ShowMenu(int which, BOOL create) {
	CActBase * child;
	switch (which) {
	case eSAVEMENU_MEDIA:
		if (create) {
			if (this->children[eSAVEMENU_MEDIA] == 0) {
				this->children[eSAVEMENU_MEDIA] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CSaveMediaMenu(this, this->children[eSAVEMENU_MEDIA], eACTFLAG_SORTED2, this->mode);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[eSAVEMENU_MEDIA]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[eSAVEMENU_MEDIA] = (eACTID)0;
		}
		break;
	case eSAVEMENU_SLOTS:
		if (create) {
			if (this->children[eSAVEMENU_SLOTS] == 0) {
				this->children[eSAVEMENU_SLOTS] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				if (this->menus[eSAVEMENU_MEDIA].cursor == 0) {
					new CSaveSlots(this, this->children[eSAVEMENU_SLOTS], eACTFLAG_SORTED2, this->mode, 0);
				} else {
					new CSaveSlots(this, this->children[eSAVEMENU_SLOTS], eACTFLAG_SORTED2, this->mode, 1);
				}
			}
		} else {
			child = g_lpActMan->GetAction(this->children[eSAVEMENU_SLOTS]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[eSAVEMENU_SLOTS] = (eACTID)0;
		}
		break;
	case eSAVEMENU_CONFIRM:
		if (create) {
			if (this->children[eSAVEMENU_CONFIRM] == 0) {
				this->children[eSAVEMENU_CONFIRM] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CSaveConfirmMenu(this, this->children[eSAVEMENU_CONFIRM], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[eSAVEMENU_CONFIRM]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[eSAVEMENU_CONFIRM] = (eACTID)0;
		}
		break;
	}
}

// Address: 0x000676A0
// Status: matching
void CSaveMenu::InitMenus() {
	memset(this->menus, 0, 3 * sizeof(SaveMenuList));
	this->menus[eSAVEMENU_MEDIA].id = eSAVEMENU_MEDIA;
	this->menus[eSAVEMENU_MEDIA].count = 9;
	this->menus[eSAVEMENU_MEDIA].parentMenu = -1;
	this->menus[eSAVEMENU_SLOTS].id = eSAVEMENU_SLOTS;
	this->menus[eSAVEMENU_SLOTS].count = 3;
	this->menus[eSAVEMENU_SLOTS].parentMenu = eSAVEMENU_MEDIA;
	this->menus[eSAVEMENU_CONFIRM].id = eSAVEMENU_CONFIRM;
	this->menus[eSAVEMENU_CONFIRM].count = 2;
	this->menus[eSAVEMENU_CONFIRM].parentMenu = eSAVEMENU_SLOTS;
}

// Address: 0x00067730
// Status: matching
// Fills the slot menu: from the save file (only used slots are enabled when loading), or all slots empty and
// enabled.
void CSaveMenu::FillSlotMenu(int source) {
	if (this->lists[eSAVEMENU_SLOTS] != NULL) {
		memset(this->lists[eSAVEMENU_SLOTS], 0, this->menus[eSAVEMENU_SLOTS].count * sizeof(SaveMenuItem));
		switch (source) {
		case SOURCE_FILE: {
			SaveFile * data = this->m_lpvSaveData;
			if (data != NULL) {
				for (int i = 0; i < this->menus[eSAVEMENU_SLOTS].count; i++) {
					this->lists[eSAVEMENU_SLOTS][i].index = i;
					this->lists[eSAVEMENU_SLOTS][i].next = eSAVEMENU_CONFIRM;
					if (this->mode == eSAVEMODE_SAVE) {
						this->lists[eSAVEMENU_SLOTS][i].enabled = TRUE;
					} else if (data->slots[i].used == TRUE) {
						this->lists[eSAVEMENU_SLOTS][i].enabled = TRUE;
					}
					this->lists[eSAVEMENU_SLOTS][i].slotUsed = data->slots[i].used;
				}
			}
			break;
		}
		case SOURCE_NEW:
			for (int i = 0; i < this->menus[eSAVEMENU_SLOTS].count; i++) {
				this->lists[eSAVEMENU_SLOTS][i].index = i;
				this->lists[eSAVEMENU_SLOTS][i].next = eSAVEMENU_CONFIRM;
				this->lists[eSAVEMENU_SLOTS][i].enabled = TRUE;
				this->lists[eSAVEMENU_SLOTS][i].slotUsed = 0;
			}
			break;
		}
	}
}

// Address: 0x001FB8FC
RumbleKey g_rumbleLongLeftKeys[3] = {
	{ 0, 0xffff },
	{ 0x14, 0xffff },
	{ 0x3b, 0 }
};

// Address: 0x001FB908
RumbleKey g_rumbleLongRightKeys[3] = {
	{ 0, 0xffff },
	{ 0x1e, 0xffff },
	{ 0x3b, 0 }
};

// Address: 0x001FB914
RumblePattern g_rumbleLongPattern[1] = {
	{ 0x3c, g_rumbleLongLeftKeys, g_rumbleLongRightKeys }
};

// Address: 0x001FB920
RumbleKey g_rumbleShortLeftKeys[2] = {
	{ 0, 0xffff },
	{ 0x1e, 0xffff }
};

// Address: 0x001FB928
RumbleKey g_rumbleShortRightKeys[2] = {
	{ 0, 0xffff },
	{ 0x1e, 0xffff }
};

// Address: 0x001FB930
RumblePattern g_rumbleShortPattern[1] = {
	{ 0x1e, g_rumbleShortLeftKeys, g_rumbleShortRightKeys }
};

extern RumbleKey g_rumbleLongLeftKeys[3];
extern RumbleKey g_rumbleLongRightKeys[3];
extern RumbleKey g_rumbleShortLeftKeys[2];
extern RumbleKey g_rumbleShortRightKeys[2];
extern RumblePattern g_rumbleLongPattern[1];
extern RumblePattern g_rumbleShortPattern[1];
// Address: 0x001FB93C
RumblePattern * g_rumblePatterns[3] = {
	g_rumbleLongPattern,
	g_rumbleShortPattern,
	0
};

// Address: 0x00251F2C
CRumble g_rumble;
