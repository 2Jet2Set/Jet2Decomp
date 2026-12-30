/* JSRF Decompilation: JSRF/Menu/CLogoScreen.cpp
CLogoScreen, the logos at the start of the game, and StartLogos, which makes it.
*/

#include "CLogoScreen.hpp"
#include "../Event/ActSequence.hpp"
#include "CharacterGridMenu.hpp"   // MenuVertex
#include "../Event/CFadeManager.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Input/PadHost.hpp"
#include "../Files/CCacheBuilder.hpp"

extern D3DCOLOR g_logoBgColours[6];
extern MenuVertex g_segaLogoVerticesJapanese[];
extern MenuVertex g_segaLogoVerticesEnglish[];
extern MenuVertex g_smilebitLogoVertices[][4];
extern MenuVertex g_dolbyLogoVertices[][4];
extern MenuVertex * g_adxLogoVertices[];
extern MenuVertex * g_legalLogoVertices[];

// Address: 0x0007E6A0
// Status: matching
CLogoScreen::CLogoScreen(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->logoDisplayState = STATE_SEGA_FADES_IN;
	this->logoSustainedFramecount = 0;
	this->skipAttempted = 0;
	this->cacheBuilderStarted = 0;
	this->language = g_Language.Get();
	this->adxLogoBufIndex = g_Language.GetId();
	this->logosTexKey = (int)FileGet(eFILETYPE_LOGO, 0, 0, 0);
	this->legalTexKey = (int)FileGet(eFILETYPE_LOGO, 1, 0, 0);
	((CDrawFactory *)g_drawFactory)->CreateQuadBatch(1, 0, &this->quads);
	SetFadeStartColour(0xFF000000);
	SetFadeEndColour(0, 1.0f / 120.0f);
	g_pMGameGLInterface->setClearColour(g_logoBgColours[this->logoDisplayState / 3]);
	AllocFileLoader(NULL);
}

// Address: 0x0007E2F0
// Status: matching
CLogoScreen::~CLogoScreen() {
	CancelFileLoader();
	deactivateCacheBuilder();
	if (this->quads != NULL) {
		this->quads->Release();
	}
}

// Address: 0x0007E360
// Status: matching
void CLogoScreen::Exec0Default() {
	g_lpActMan->DrawChildren();
	if ((g_inputs[0].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[1].pressedButtonMask & (ePAD_A | ePAD_START)) ||
		(g_inputs[2].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[3].pressedButtonMask & (ePAD_A | ePAD_START))) {
		this->skipAttempted = 1;
	}
	UINT logoDisplayState = this->logoDisplayState;
	switch (logoDisplayState) {
	case STATE_SEGA_FADES_IN:
	case STATE_SMILEBIT_FADES_IN:
	case STATE_ADX_FADES_IN:
	case STATE_DOLBY_FADES_IN:
		if (IsFadeOver()) {
			this->logoSustainedFramecount = 0;
			this->logoDisplayState = this->logoDisplayState + 1;
		} else if (this->skipAttempted != 0) {
			this->skipAttempted = 0;
			this->logoSustainedFramecount = 0;
			this->logoDisplayState = this->logoDisplayState + 2;
			SetFadeEndColour(0xFF000000, 1.0f / 120.0f);
		}
		break;
	case STATE_SEGA_STAYS:
	case STATE_SMILEBIT_STAYS:
	case STATE_ADX_STAYS:
	case STATE_DOLBY_STAYS:
		this->logoSustainedFramecount++;
		if (this->logoSustainedFramecount > 120) {
			this->logoDisplayState = logoDisplayState + 1;
			SetFadeEndColour(0xFF000000, 1.0f / 120.0f);
		} else if (this->skipAttempted != 0) {
			this->skipAttempted = 0;
			this->logoDisplayState = logoDisplayState + 1;
			SetFadeEndColour(0xFF000000, 1.0f / 120.0f);
		}
		break;
	case STATE_SEGA_FADES_OUT:
	case STATE_SMILEBIT_FADES_OUT:
	case STATE_ADX_FADES_OUT:
	case STATE_DOLBY_FADES_OUT:
		if (IsFadeOver()) {
			this->logoDisplayState = this->logoDisplayState + 1;
			SetFadeEndColour(0, 1.0f / 120.0f);
		} else if (this->skipAttempted != 0) {
			this->skipAttempted = 0;
		}
		break;
	case STATE_LEGAL_FADES_IN:
		if (IsFadeOver()) {
			this->logoSustainedFramecount = 0;
			this->logoDisplayState = this->logoDisplayState + 1;
		}
		break;
	case STATE_LEGAL_STAYS:
		this->logoSustainedFramecount++;
		if (this->logoSustainedFramecount > 720) {
			this->logoDisplayState = STATE_LEGAL_FADES_OUT;
			SetFadeEndColour(0xFF000000, 1.0f / 120.0f);
		} else if (this->logoSustainedFramecount > 420 && this->skipAttempted != 0) {
			this->logoDisplayState = STATE_LEGAL_FADES_OUT;
			SetFadeEndColour(0xFF000000, 1.0f / 120.0f);
		}
		break;
	case STATE_LEGAL_FADES_OUT:
		if (IsFadeOver()) {
			this->logoDisplayState = STATE_END;
		}
		break;
	case STATE_END:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	if (this->cacheBuilderStarted == 0 && IsFileLoaderNotAllocated()) {
		this->cacheBuilderStarted = 1;
		activateCacheBuilder(-1);
	}
}

// Address: 0x0007E550
// Status: matching
void CLogoScreen::DrawListDefault(unsigned phase) {
	int texKey = this->logosTexKey;
	UINT logoIndex = this->logoDisplayState / 3;
	const void * logoBuf;
	switch (logoIndex) {
	case LOGO_SEGA:
		if (this->language == eLANGUAGE_JA) {
			logoBuf = g_segaLogoVerticesJapanese;
		} else {
			logoBuf = g_segaLogoVerticesEnglish;
		}
		break;
	case LOGO_SMILEBIT:
		logoBuf = g_smilebitLogoVertices;
		break;
	case LOGO_ADX:
		logoBuf = g_adxLogoVertices[this->adxLogoBufIndex];
		break;
	case LOGO_DOLBY:
		logoBuf = g_dolbyLogoVertices;
		break;
	case LOGO_LEGAL:
		logoBuf = g_legalLogoVertices[this->language];
		texKey = this->legalTexKey;
	}
	g_pMGameGLInterface->setClearColour(g_logoBgColours[logoIndex]);
	g_pMGameGLInterface->clear(D3DCLEAR_TARGET);
	this->quads->SetDepth(2.0f, 1.0f);
	this->quads->AppendQuads(logoBuf, 1, eQUADSOURCE_FOURCORNERS);
	SET_LIGHTING(FALSE);
	SET_TEXTURE(0, g_textureSlots.getTexIndex(texKey));
	this->quads->DrawQuads(1);
}

// Address: 0x0007E7B0
// Status: matching
// CLogoScreen::`scalar_deleting_destructor', generated with the vtable.

inline void CLogoScreen::DrawListFreezeCam(unsigned) {
}

// Address: 0x0007E7D0
// Status: matching
void StartLogos(CActSequence * director) {
	new CLogoScreen(director, eACTID_LOGOS, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_BLENDED1));
}

// Address: 0x0020D498
D3DCOLOR g_logoBgColours[6] = {
	0xff000000, 0xffffffff, 0xff000000, 0x231f20, 0xff000000, 0
};

// Address: 0x0020D4B0
MenuVertex g_segaLogoVerticesJapanese[4] = {
	{ 160.0f, 163.0f, 0xFFFFFFFF, 0, 0.007827789f, 0.30332682f },
	{ 476.0f, 163.0f, 0xFFFFFFFF, 0, 0.62035227f, 0.30332682f },
	{ 160.0f, 318.0f, 0xFFFFFFFF, 0, 0.007827789f, 0.60665363f },
	{ 476.0f, 318.0f, 0xFFFFFFFF, 0, 0.62035227f, 0.60665363f }
};

// Address: 0x0020D510
MenuVertex g_segaLogoVerticesEnglish[4] = {
	{ 160.0f, 165.0f, 0xFFFFFFFF, 0, 0.007827789f, 0.0058708414f },
	{ 478.0f, 165.0f, 0xFFFFFFFF, 0, 0.63013697f, 0.0058708414f },
	{ 160.0f, 311.0f, 0xFFFFFFFF, 0, 0.007827789f, 0.2935421f },
	{ 478.0f, 311.0f, 0xFFFFFFFF, 0, 0.63013697f, 0.2935421f }
};

// Address: 0x0020D570
MenuVertex g_smilebitLogoVertices[4][4] = {
	{
		{ 211.0f, 187.0f, 0xFFFFFFFF, 0, 0.8375734f, 0.0039138943f },
		{ 434.0f, 187.0f, 0xFFFFFFFF, 0, 0.8375734f, 0.43639922f },
		{ 211.0f, 290.0f, 0xFFFFFFFF, 0, 0.6379648f, 0.0039138943f },
		{ 434.0f, 290.0f, 0xFFFFFFFF, 0, 0.6379648f, 0.43639922f }
	},
	{
		{ 232.0f, 141.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.6144814f },
		{ 408.0f, 141.0f, 0xFFFFFFFF, 0, 0.3483366f, 0.6144814f },
		{ 232.0f, 337.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.99804306f },
		{ 408.0f, 337.0f, 0xFFFFFFFF, 0, 0.3483366f, 0.99804306f }
	},
	{
		{ 239.0f, 141.0f, 0xFFFFFFFF, 0, 0.35420743f, 0.6164383f },
		{ 401.0f, 141.0f, 0xFFFFFFFF, 0, 0.6712329f, 0.6164383f },
		{ 239.0f, 336.0f, 0xFFFFFFFF, 0, 0.35420743f, 0.99804306f },
		{ 401.0f, 336.0f, 0xFFFFFFFF, 0, 0.6712329f, 0.99804306f }
	},
	{
		{ 239.0f, 133.0f, 0xFFFFFFFF, 0, 0.67906064f, 0.58317024f },
		{ 401.0f, 133.0f, 0xFFFFFFFF, 0, 0.9960861f, 0.58317024f },
		{ 239.0f, 344.0f, 0xFFFFFFFF, 0, 0.67906064f, 0.9960861f },
		{ 401.0f, 344.0f, 0xFFFFFFFF, 0, 0.9960861f, 0.9960861f }
	}
};

// Address: 0x0020D6F0
MenuVertex g_dolbyLogoVertices[3][4] = {
	{
		{ 213.0f, 201.0f, 0xFFFFFFFF, 0, 0.99804306f, 0.0039138943f },
		{ 425.0f, 201.0f, 0xFFFFFFFF, 0, 0.99804306f, 0.4187867f },
		{ 213.0f, 277.0f, 0xFFFFFFFF, 0, 0.84931505f, 0.0039138943f },
		{ 425.0f, 277.0f, 0xFFFFFFFF, 0, 0.84931505f, 0.4187867f }
	},
	{
		{ 113.0f, 74.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.0039138943f },
		{ 545.0f, 74.0f, 0xFFFFFFFF, 0, 0.84931505f, 0.0039138943f },
		{ 113.0f, 404.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.6497065f },
		{ 545.0f, 404.0f, 0xFFFFFFFF, 0, 0.84931505f, 0.6497065f }
	},
	{
		{ 94.0f, 52.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.0039138943f },
		{ 537.0f, 52.0f, 0xFFFFFFFF, 0, 0.8708415f, 0.0039138943f },
		{ 94.0f, 411.0f, 0xFFFFFFFF, 0, 0.0039138943f, 0.7064579f },
		{ 537.0f, 411.0f, 0xFFFFFFFF, 0, 0.8708415f, 0.7064579f }
	}
};


// Address: 0x0020D810
MenuVertex * g_adxLogoVertices[3] = {
	g_smilebitLogoVertices[1],
	g_smilebitLogoVertices[2],
	g_smilebitLogoVertices[3]
};

// Address: 0x0020D81C
MenuVertex * g_legalLogoVertices[7] = {
	g_dolbyLogoVertices[1],
	g_dolbyLogoVertices[2],
	g_dolbyLogoVertices[2],
	g_dolbyLogoVertices[2],
	g_dolbyLogoVertices[2],
	g_dolbyLogoVertices[2],
	0
};
