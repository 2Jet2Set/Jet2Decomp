/* JSRF Decompilation: JSRF/Event/CFadeManager.cpp
CFadeManager, the screen fade of the game, and the functions that the rest of the game calls it by.
*/

#include "CEventCamera.hpp"

// Address: 0x00024670
// Status: matching
CFadeManager::CFadeManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | (eACTFLAG_DRAWLAST | eACTFLAG_NODRAWLIST));
	this->m_dwZSort = 10;
	for (int i = 0; i < 4; i++) {
		this->m_fColour[i] = 0.0f;
		this->m_fEndColour[i] = 0.0f;
	}
	this->m_dwCurrentColour = 0;
	this->m_bFadeOver = 1;
	this->m_fSpeed = 1.0f / 60.0f;
}

// Address: 0x000246E0
// Status: matching
// CFadeManager::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000243F0
// Status: matching
CFadeManager::~CFadeManager() {
}

// Address: 0x00024700
// Status: matching
// Moves each channel of the colour towards the end colour by m_fSpeed.
void CFadeManager::Exec0Default() {
	if (this->m_bFadeOver == 0) {
		int reached = 0;
		for (int i = 0; i < 4; i++) {
			float * start = &this->m_fColour[i];
			float * end = &this->m_fEndColour[i];
			if (*start == *end) {
				reached++;
			}
			if (*start < *end) {
				*start += this->m_fSpeed;
				if (*start >= *end) {
					*start = *end;
					reached++;
				}
			}
			if (*start > *end) {
				*start -= this->m_fSpeed;
				if (*start <= *end) {
					*start = *end;
					reached++;
				}
			}
		}
		if (reached == 4) {
			this->m_bFadeOver = 1;
		}
		this->m_dwCurrentColour = this->PackColour(this->m_fColour);
	}
}

// Address: 0x00024400
// Status: matching
void CFadeManager::DrawListDefault(unsigned) {
	if (this->m_dwCurrentColour & 0xFF000000) {
		g_fadeManagerQuad[0].colour = this->m_dwCurrentColour;
		g_fadeManagerQuad[1].colour = this->m_dwCurrentColour;
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		g_quadBatch->SetDepth(1.0f, 0);
		g_quadBatch->DrawQuad(g_fadeManagerQuad, 1);
		g_quadBatch->SetDepth(5.0f, 0);
	}
}

// Address: 0x00024480
// Status: matching
void CFadeManager::SetStartColour(DWORD packed) {
	this->m_bFadeOver = 1;
	this->m_fColour[0] = (packed >> 24) * (1.0f / 255.0f);
	this->m_fColour[1] = ((packed >> 16) & 0xFF) * (1.0f / 255.0f);
	this->m_fColour[2] = ((packed >> 8) & 0xFF) * (1.0f / 255.0f);
	this->m_fColour[3] = (packed & 0xFF) * (1.0f / 255.0f);
	this->m_dwCurrentColour = packed;
}

// Address: 0x00024540
// Status: matching
void CFadeManager::SetEndColour(DWORD packed, float fSpeed) {
	this->m_bFadeOver = 0;
	this->m_fEndColour[0] = (packed >> 24) * (1.0f / 255.0f);
	this->m_fEndColour[1] = ((packed >> 16) & 0xFF) * (1.0f / 255.0f);
	this->m_fEndColour[2] = ((packed >> 8) & 0xFF) * (1.0f / 255.0f);
	this->m_fEndColour[3] = (packed & 0xFF) * (1.0f / 255.0f);
	this->m_fSpeed = fSpeed;
}

// Limits the four channels to 0 to 1 and packs them as A8R8G8B8.
DWORD CFadeManager::PackColour(float * colour) {
	for (UINT i = 0; i < 4; i++) {
		colour[i] = fmin(colour[i], 1.0f);
		colour[i] = fmax(colour[i], 0.0f);
	}
	DWORD packed = (int)(colour[0] * 255.0f);
	packed = (packed << 8) | (int)(colour[1] * 255.0f);
	packed = (packed << 8) | (int)(colour[2] * 255.0f);
	packed = (packed << 8) | (int)(colour[3] * 255.0f);
	return packed;
}

// Address: 0x00024600
// Status: matching
void SetFadeStartColour(DWORD packed) {
	CFadeManager * fade = (CFadeManager *)g_lpActMan->GetAction(eACTID_FADEMANAGER);
	if (fade != NULL) {
		fade->SetStartColour(packed);
	}
}

// Address: 0x00024620
// Status: matching
void SetFadeEndColour(DWORD packed, float fSpeed) {
	CFadeManager * fade = (CFadeManager *)g_lpActMan->GetAction(eACTID_FADEMANAGER);
	if (fade != NULL) {
		fade->SetEndColour(packed, fSpeed);
	}
}

// Address: 0x00024650
// Status: matching
BOOL IsFadeOver() {
	CFadeManager * fade = (CFadeManager *)g_lpActMan->GetAction(eACTID_FADEMANAGER);
	if (fade != NULL) {
		return fade->m_bFadeOver;
	}
	return 1;
}

// Address: 0x001EC020
__declspec(align(32)) ScreenVertex g_fadeManagerQuad[2] = {
	{ 0.0f, 0.0f, 0xffffffff, 0.0f, 0.0f, 0.0f },
	{ 640.0f, 480.0f, 0xffffffff, 0.0f, 1.0f, 1.0f }
};
