/* JSRF Decompilation: JSRF/Graffiti/GraffitiPicker.cpp
CGraffitiPicker's constructor, destructor and helpers, the names of the tags, and the files of the picked ones.
*/

#include "GraffitiTagEdit.hpp"
#include "../Files/Language.hpp"

// Address: 0x001244E0
// Status: matching
// Takes the first player's selected tags from the save data.
CGraffitiPicker::CGraffitiPicker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED1);
	this->state = STATE_START;
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	g_tagBufferSS = new WORD[0x4000];
	g_tagBufferS = new WORD[0x4000];
	g_tagBufferM = new WORD[0x20000];
	g_tagBufferL = new WORD[0x20000];
	g_tagBufferXL = new WORD[0x40000];
	menu->CreateTextures();
	menu->CreatePictureBackgroundQuads();
	menu->CreatePreviewQuads();
	g_lpActMan->SetGlobal(eGLOBAL_TAGSCANDONE, 1);
	menu->tags[0].selected[eTAGTYPE_SS] = g_SaveData.GetSelectedTag(0, eTAGTYPE_SS, FALSE);
	menu->tags[0].selected[eTAGTYPE_S] = g_SaveData.GetSelectedTag(0, eTAGTYPE_S, FALSE);
	menu->tags[0].selected[eTAGTYPE_M] = g_SaveData.GetSelectedTag(0, eTAGTYPE_M, FALSE);
	menu->tags[0].selected[eTAGTYPE_L] = g_SaveData.GetSelectedTag(0, eTAGTYPE_L, FALSE);
	menu->tags[0].selected[eTAGTYPE_XL] = g_SaveData.GetSelectedTag(0, eTAGTYPE_XL, FALSE);
	menu->tags[0].custom[eTAGTYPE_SS] = g_SaveData.GetCustomTagSelected(0, eTAGTYPE_SS, FALSE);
	menu->tags[0].custom[eTAGTYPE_S] = g_SaveData.GetCustomTagSelected(0, eTAGTYPE_S, FALSE);
	menu->tags[0].custom[eTAGTYPE_M] = g_SaveData.GetCustomTagSelected(0, eTAGTYPE_M, FALSE);
	menu->tags[0].custom[eTAGTYPE_L] = g_SaveData.GetCustomTagSelected(0, eTAGTYPE_L, FALSE);
	menu->tags[0].custom[eTAGTYPE_XL] = g_SaveData.GetCustomTagSelected(0, eTAGTYPE_XL, FALSE);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {
			this->tags[i].selected[j] = menu->tags[i].selected[j];
			this->tags[i].custom[j] = menu->tags[i].custom[j];
		}
	}
}

// Address: 0x00124700
// Status: matching
CGraffitiPicker::~CGraffitiPicker() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (g_tagBufferSS != NULL) {
		delete[] g_tagBufferSS;
		g_tagBufferSS = NULL;
	}
	if (g_tagBufferS != NULL) {
		delete[] g_tagBufferS;
		g_tagBufferS = NULL;
	}
	if (g_tagBufferM != NULL) {
		delete[] g_tagBufferM;
		g_tagBufferM = NULL;
	}
	if (g_tagBufferL != NULL) {
		delete[] g_tagBufferL;
		g_tagBufferL = NULL;
	}
	if (g_tagBufferXL != NULL) {
		delete[] g_tagBufferXL;
		g_tagBufferXL = NULL;
	}
	menu->FreeTextures();
	menu->ReleasePictureBackgroundQuads();
	menu->ReleasePreviewQuads();
}

// Address: 0x001247F0
// Status: matching
// Writes the picked tag of a size over the default one on the cache drive (g_tagFiles). Each case closes the
// file itself: closed behind the switch the function compiles differently.
BOOL CGraffitiPicker::WriteTagFile(int size) {
	if (size <= eTAGTYPE_XL && size >= eTAGTYPE_SS) {
		HANDLE file = CreateFile(g_tagFiles[size].path, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if (file != INVALID_HANDLE_VALUE) {
			DWORD written;
			// a defect: a write that fails leaves the file open
			switch (size) {
			case eTAGTYPE_SS:
				if (WriteFile(file, g_tagBufferSS, g_tagBufferSizes[eTAGTYPE_SS], &written, NULL)) {
					CloseHandle(file);
					return TRUE;
				}
				break;
			case eTAGTYPE_S:
				if (WriteFile(file, g_tagBufferS, g_tagBufferSizes[eTAGTYPE_S], &written, NULL)) {
					CloseHandle(file);
					return TRUE;
				}
				break;
			case eTAGTYPE_M:
				if (WriteFile(file, g_tagBufferM, g_tagBufferSizes[eTAGTYPE_M], &written, NULL)) {
					CloseHandle(file);
					return TRUE;
				}
				break;
			case eTAGTYPE_L:
				if (WriteFile(file, g_tagBufferL, g_tagBufferSizes[eTAGTYPE_L], &written, NULL)) {
					CloseHandle(file);
					return TRUE;
				}
				break;
			case eTAGTYPE_XL:
				if (WriteFile(file, g_tagBufferXL, g_tagBufferSizes[eTAGTYPE_XL], &written, NULL)) {
					CloseHandle(file);
					return TRUE;
				}
				break;
			}
		}
	}
	return FALSE;
}

// Address: 0x001248C0
// Status: matching
// Shows the tags of the size that the player has collected.
void CGraffitiPicker::ShowCollectedTags() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (menu->tagType != eGRAFFITITAGTYPE_CUSTOM) {
		for (int i = 0; i < 28; i++) {
			if (g_SaveData.GetSoulCollectedByType((eTAGTYPE)menu->tagType, i) == TRUE) {
				menu->listShown[0x19 + i] = TRUE;
			}
		}
	}
}

// Address: 0x00124910
// Status: matching
// Shows the cells of the page that hold a good save.
void CGraffitiPicker::ShowSavedTags() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	int row = menu->page * 28;
	for (int i = 0; i < 28; i++) {
		if (menu->slotGood[row + i] != 0) {
			menu->listShown[0x37 + i] = TRUE;
		}
	}
}

// Address: 0x00124950
// Status: matching
// Draws the name of the selected tag.
void CGraffitiPicker::DrawTagName(float alpha) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	D3DCOLOR colour;
	if (alpha >= 1.0f) {
		colour = 0xFFFFFFFF;
	} else {
		colour = ((int)(alpha * 255.0f) << 24) | 0xFFFFFF;
	}
	switch ((UINT)g_Language.Get()) {
	case eLANGUAGE_JA:
		drawTextNow(240.0f, 172.0f, 1.0f, colour, 0.8f, 0.8f, tagNames_ja[menu->tagIndex]);
		break;
	case eLANGUAGE_EN:
	case eLANGUAGE_FR:
	case eLANGUAGE_DE:
	case eLANGUAGE_ES:
	case 5:
		drawTextNow(240.0f, 172.0f, 1.0f, colour, 0.9f, 0.8f, tagNames_en[menu->tagIndex]);
		break;
	}
}

// Address: 0x00124A00
// Status: matching
// Draws the hint of the state at the bottom left.
void CGraffitiPicker::DrawPageCaption() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	int state = this->state;
	if (state == STATE_START) {
		return;
	}
	D3DCOLOR colour;
	if (menu->alpha >= 1.0f) {
		colour = 0xFFFFFFFF;
	} else {
		colour = ((int)(menu->alpha * 255.0f) << 24) | 0xFFFFFF;
	}
	switch (state) {
	case STATE_PICK_TYPE:
	case 9:
	case STATE_FADE_IN_TEXTS:
		drawTextNow(48.0f, 378.0f, 1.0f, colour, 0.8f, 0.8f, g_pageCaptionRows[g_Language.Get()][menu->tagType]);
		break;
	case STATE_PICK_CELL:
	case STATE_SCAN:
	case STATE_WAIT_FOR_RESCAN:
	case STATE_LOAD_TAG:
	case STATE_NOT_READ:
		drawTextNow(48.0f, 378.0f, 1.0f, colour, 0.8f, 0.8f, g_pageCaptionRows[g_Language.Get()][7]);
		break;
	case STATE_ASK:
		drawTextNow(48.0f, 378.0f, 1.0f, colour, 0.8f, 0.8f, g_pageCaptionRows[g_Language.Get()][8]);
		break;
	}
}

// Address: 0x00124B00
// Status: matching
// CGraffitiPicker::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00226F40
char * tagNames_ja[140] = {
	"\203J\203C\203e\203\223\203K\203g\203}\203b\203^\203g\203L",
	"\203V\203\203\203J\203V\203\203\203J\203u\203V\203\205\201[",
	"\203w\203C\203Y",
	"\203j\203\205\201[\203X\203e\203C\203\213\203X\203v\203\211\203b\203V\203\205",
	"\203Z\203C\203M\203\212\201[\203_\201[\203J\203\200",
	"\203t\203N\203\215\203E",
	"\203\\\203\214\203n\203V\203}\203b\203e\203I\203C\203e\203N\203_\203T\203C",
	"\203G\203X\203I",
	"\203A\201[\203\213",
	"\203^\203O\203C\203\223\203O",
	"\203\206\203j\203R\201[\203\223",
	"\203X\203N\203\212\201[\203~\203\223",
	"\203n\203\223\203j\203\203\203A\203\223\203O\203\212\201[",
	"\203R\203\214\203J\203\211\203_\203\223\203_\203\223\203f\203J\203N\203i\203\213",
	"\203o\203C\203I\203\214\203b\203g",
	"\203T\203\201\203L\203o",
	"\203h\203\223\203T\203u\203\215\201[\203`\203\207",
	"\203N\203\212\201[\203\223\203X\203^\203C\203\213",
	"\203L\203\205\201[\203u\203{\201[\203\223",
	"\203[\203\215\203r\201[\203g",
	"\203^\203C\203\210\203E\203g\203s\203G\203\215\203m\203~\203N\203X\203`\203\203\201[",
	"\203G\203X\203G\203C\203`",
	"\203X\203s\203\223",
	"\203G\203X\203g\203W\201[\203g\203s\201[\203m\203g\203D\203\212\201[",
	"\203|\203C\203Y\203\223\203W\203\203\203\200",
	"\203o\203@\201[\203\200",
	"\203f\203B\203{\201[\203e\203b\203h\203g\203D\201[\203\206\201[",
	"\203O\203\211\203C\203\223\203h\203R\201[\203\223",
	"\203w\203C\203Y",
	"\203\201\203\211\203\201\203\211\203{\203\204\203{\201[\203\204",
	"\203\217\203C\203\213\203h\203~\203X\203e\203B",
	"\203V\203\205\203\212\203\223\203v\203Z\203C\203W\203\223",
	"\203M\203W\203\223\203J\203T\203\214\203^\203c\203m\203m\203X\203}\203L",
	"\203\215\203b\203N\203V\203`\203\203\203E\203\217\203\210\203\223",
	"\203t\201[\203\213\203}\201[\203N",
	"\203\214\203b\203h\203}\203X\203^\201[\203h",
	"\203\217\203C\203G\203\200",
	"\203`\203\207\203\223\203}\203Q\203b\203e\203h\203E\203\210",
	"\203E\203V\203m\203A\203^\203}\203m\203z\203l",
	"\203V\203\205\203~\203n\203K\201[\203f\203j\203\223\203O",
	"\203g\203\223\203r\203j\203A\203u\203\211\203A\203Q",
	"\203\\\203\214\203n\203`\203\207\203b\203g\203C\203J\203\223\203i",
	"\203V\203m\203r\203m\203I\203L\203e",
	"\203J\203\223\203Z\203\223\203\212\203\207\203N\203c\203\210\203V\203I\201[\203s\201[\203G\203k",
	"\203\204\203L\203u\203^",
	"\203L\203\205\201[\203o\203\223\203I\203\204\203W",
	"\203E\203F\203\213\203C\203b\203c\203I\201[\203o\201[",
	"\203[\203\215\203r\201[\203g",
	"\203E\203B\203O\203^\203O",
	"\203\211\203b\203L\201[\203n\203j\203G\203\213",
	"\203\212\203G\203\212\203G\203h\203\215\203b\203v",
	"\203`\203\207\203E\203S\203E\203L\203\223\203X\201[\203p\201[\203Y\203m\203E",
	"\203|\203C\203Y\203\223\203W\203\203\203\200",
	"\203L\203P\203\223\203h\203X\203p\201[\203G\203X\203L\203\205\203E",
	"\203E\203Q\203D\203V\203\205\203\213\201[\203\200",
	"\203}\203C\203\210\203}\203C\203\210\203m\203f\203L\203S\203g",
	"\203\\\203R\203`\203\207\203b\203g\203h\203C\203e\201[",
	"\203w\203C\203Y",
	"\203K\203E\203K\203E\203S\203u\203b",
	"\203S\201[\203\213\203h\203M\203\207\203L\203\223\203t\203B\203b\203V\203\205",
	"\203|\203\223\203v\203A\203E\203g",
	"\203r\201[\203r\201[\203X\203^\201[",
	"\203E\203c\203N\203V\203C\203{\203f\203B\203\211\203C\203\223",
	"\203z\203m\203I\203m\203A\203t\203\215\203o\203\223\203`\203\207\201[",
	"\203w\203C\203Y",
	"\203O\203\213\203O\203\213\203V\203\205\203r\203r\201[\203\223",
	"\203w\203C\203Y",
	"\203j\203\203\203\223\203R\203g\203C\203b\203V\203\207\203j\203s\203J\203s\203J",
	"\203A\203b\203g\203\223\203_",
	"\203t\203\212\203_\203V\203w",
	"\203e\203b\203N",
	"\203`\203\205\203E\203V\203\203\203V\203}\203V\203\207",
	"\203e\203\223\203^\203J\203N\203E\203}\203R\203G\203\213\203A\203L",
	"\203X\203\211\203C\203\200\203{\203C\203X",
	"\203[\203\215\203r\201[\203g",
	"\203W\203\203\203}\203V\203i\203C\203f\203I\203l\203K\203C",
	"\203\206\201[\203A\201[\203\213\203G\203X",
	"\203|\203C\203Y\203\223\203W\203\203\203\200",
	"\203f\203B\201[\203t\203@\203\223",
	"\203x\203F\203C\203B\203u\203D\201[\203}\203@\201[\201[\203\223",
	"\203\215\203b\203N\203_\203}\203V\203C\203A\203t\203\214\203\213\203O\203\211\203t\203e\203B",
	"\203A\203J\203S\203m\203^\203}\203V\203C\203q\203\203\203N\203}\203f",
	"\203o\203u\203\213\203\214\203^\201[\203Y",
	"\203\201\203C\203h",
	"\203R\203X\203\202\203\222\203J\203\223\203W\203\213",
	"\203J\203W\203\205\201[\203n\223\361\203p\201[\203Z\203\223\203g\203f\203}\203\223\203^\203\223",
	"\203\212\201[\203[\203\223\203g\203i\203K\203\201",
	"\203W\203\203\203X\203g\203\211\203C\203N\203U\203b\203g",
	"\203A\203\214\203g\203A\203\214\203\222\203n\203i\203\214\203i\203C\203\210\203E\203j",
	"\203[\203\215\203r\201[\203g",
	"\203|\203C\203Y\203\223\203W\203\203\203\200",
	"\203V\203l\203V\203l\203_\203\223",
	"\203u\203\214\203C\203Y",
	"\203`\203\207\203b\203g\203\\\203R\203}\203f\203C\203b\203e\203L\203}\203X",
	"\203C\203J\203C\203w\203m\203A\203i",
	"\203`\203J\203Z\203J\203C",
	"\203R\203\217\203C\203R\203\217\203C",
	"\203h\203R\203j\203f\203\202\203J\203N\203\210",
	"\203\\\203j\203b\203N\203G\203\223\203J\203N\203R\203E\203Q\203L",
	"\203J\203\211\203T\203\217\203Q\203\223\203J\203C",
	"\203o\203\223\203r\203B\201[\203N\203\211\203V\203\205\203T\203\223\203_\201[\203n\203i\203R",
	"\203\201\203j\203n\203c\203J\203i\203C\203K\203i\203j\203J\203c\203\210\203\\\203E",
	"\203n\203`\203\205\203E\203\213\203C\203P\203C\203W\203\223\203\213\203C",
	"\203c\203I\201[\203O",
	"\203m\201[\203N\203\212\203A\203A\203E\203g",
	"\203R\203\223\203v\203\214\203b\203N\203X\203u\203\211\203b\203N",
	"\203C\203\223\203h",
	"\203`\201[\203Y",
	"\203t\203@\203b\203g\203r\201[\203c",
	"\203Z\203\213",
	"\203_\201[\203E\203B\203\223",
	"\203p\203\217\201[\203A\203b\203v",
	"\203X\203y\201[\203X\203\215\201[\203h\203X\203^\201[",
	"\203`\203\203\203C\203i\203V\203\223\203h\203\215\201[\203\200",
	"\203w\203C\203Y",
	"\203A\203\223\203h\203\215\203\201\203_",
	"\203`\203\213\203`\203\213\203s\201[\203X\203t\203\213",
	"\203S\203b\203c\203C\203A\203S\203K\203G\203\214\203K\203\223\203g",
	"\203g\201[\203L\203\207\201[\203f\203\223\203g\201[",
	"\203[\203\215\203r\201[\203g",
	"\203M\203U\203M\203U\203m\203_\203\223\203y\203\223",
	"\203|\203R\203|\203R\203V\203^\203J\203\223\203W\203f",
	"\203C\201[\203u\203\213",
	"\203n\203W\203}\203\213\203g\203L\203m\203A\203c\203T",
	"\203|\203C\203Y\203\223\203W\203\203\203\200",
	"\203G\203N\203^",
	"\203R\203Y",
	"\203V\203[\203\223\203m\203`\203J\203\211\203\222\203q\203\207\203E\203Q\203\223",
	"\203g\203\211\203\223\203X\203y\203A\203\214\203\223\203c",
	"\203E\203\213\203g\203\211\203{\203b\203N\203X",
	"\203\201\203K\203\215",
	"\203\211\203u\203D\203\223\203u\203D\203\223",
	"\203_\203C\203X\203P\203C",
	"\203\211\203b\203h",
	"\203Z\203C\203\213\203c\201[",
	"\203e\203B\201[\203G\203t\203A\203C\203G\203C\203`",
	"\203`\203\213\203`\203\213\203s\201[\203X\203t\203\213",
	"\203w\203\212\203E\203\200",
	"\203X\201[\203p\201[\203\202\203^\201[\203h",
	"\203C\203^\203N\203e\203\202\203K\203}\203\223"
};

// Address: 0x00227170
char * tagNames_en[140] = {
	"When spinning stops...",
	"Shake Shake",
	"Haze",
	"Newstailsblush",
	"Heroine GUM",
	"owl",
	"Please leave it",
	"SO",
	"R",
	"Taggin'",
	"Unicorn",
	"Screamin'",
	"Evil Anger",
	"Getting Bigger and Bigger",
	"Violet",
	"Shirk bite",
	"Donzaburocho",
	"Clean Style",
	"Caboom ",
	"Zero Beat",
	"Mixture of clown and sun",
	"SH ",
	"Spin",
	"Estgeetbeenotry",
	"Poison Jam",
	"Balm",
	"Devoted to you",
	"Grind Corn",
	"Haze",
	"Small Flamin' Fire ",
	"Wild Mysty",
	"Shrimpy Alien ",
	"Personified Coiled Dragon  ",
	"I'm gonna lock you up, baby!",
	"Fool Mark",
	"Red Masterd",
	"YM",
	"How do you like the Samurai Hair?  ",
	"Cow's Head bone",
	"My hobby is gardening",
	"A piece of Fried Bean Curd",
	"That's not good...",
	"Silent Laws",
	"Easily Infected OPN",
	"Burnt Pig",
	"Cuban guy",
	"Well, it's over",
	"Zero Beat",
	"Wig Tag",
	"Lucky Honeyel",
	"Rie Rie Drop",
	"Super Metalic Brain ",
	"Poison Jam",
	"Super Dangerous Level",
	"Ugesh Room",
	"Every Nite Affair",
	"Can you screw over, please? ",
	"Haze",
	"GawlGawlGobb",
	"Golden Gold Fish",
	"Pump Out",
	"BB Star",
	"Gorgeous bodyline ",
	"Flamin' Afro-Hair Boss",
	"Haze",
	"Spinnin'",
	"Haze",
	"Shiny Kitty Cat ",
	"Oh, it is flying!",
	"Back to the beginning",
	"Tech",
	"Wanna get an injection? ",
	"High Up in the Autum Sky ",
	"Slime Voice",
	"Zero Beat",
	"Please leave me alone",
	"URS",
	"Poison Jam",
	"D-Fan",
	"BaayBoooomMaaaan ",
	"Graffiti with full of rock souls ",
	"One's soul never changes ",
	"Bubble Letters ",
	"Free 3DWildStyle M4DE graffiti",
	"I can feel the cosmic world. ",
	"Full with 2% fruit concentrated",
	"Long Slicked-back hair",
	"Just like that",
	"Don't put those two apart",
	"Zero Beat",
	"Poison Jam",
	"Die Die Bomb ",
	"Blaze",
	"Will be right back ",
	"Ikaihe no Ana ",
	"Underground World ",
	"Scary!",
	"Draw free ",
	"Sonic",
	"Karasawa Genkai",
	"Banbi Crash Thunder Hanako",
	"Small, but looks tough",
	"Reptiles-like Human Spicies ",
	"Zwerg",
	"No Clear Out",
	"Complex Black ",
	"Indo",
	"Cheez",
	"Fat Beats ",
	"Cell ",
	"Darwin ",
	"Powered Up",
	"Space Road Star",
	"China Syndrome",
	"Haze",
	"Andromeda",
	"Tiltil Peaceful",
	"Tough yet elegant looking jaw",
	"Tokyo Traditions",
	"Zero Beat",
	"Bumpy Surface",
	"Make it look like bubbly kind",
	"Evil ",
	"Burining Hot feeling ",
	"Poison Jam",
	"Ecta",
	"Coz",
	"Express the Natural Power",
	"trans parents",
	"Ultra Box",
	"Megaro",
	"Loven Boom ",
	"DiceK",
	"Rad",
	"Sail2",
	"TFIH",
	"Tiltil Peaceful",
	"Helium",
	"Super Motored ",
	"Painkiller"
};

// Address: 0x002273A0
DWORD g_tagTextureWidths[6] = {
	0x80, 0x80, 0x200, 0x200, 0x400, 0
};

// The default tag of each size, by player
// Address: 0x002273B8
int g_defaultTags[4][5] = {
	{ 0, 0x1c, 0x38, 0x54, 0x70 },
	{ 1, 0x1d, 0x39, 0x55, 0x71 },
	{ 2, 0x1e, 0x3a, 0x56, 0x72 },
	{ 3, 0x1f, 0x3b, 0x57, 0x73 }
};

// Address: 0x00227408
char * g_editorSaveFileName = "\\save.dat";

// Address: 0x0022740C
DWORD g_tagBufferSizes[5] = {
	0x8000, 0x8000, 0x40000, 0x40000, 0x80000
};

// Address: 0x00227420
GraffitiTagFile g_tagFiles[5] = {
	{ "Z:\\Media\\Mark\\DEFAULT\\GRF_S_SS.1P", { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ "Z:\\Media\\Mark\\DEFAULT\\GRF_S__S.1P", { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ "Z:\\Media\\Mark\\DEFAULT\\GRF_S__M.1P", { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ "Z:\\Media\\Mark\\DEFAULT\\GRF_S__L.1P", { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ "Z:\\Media\\Mark\\DEFAULT\\GRF_S_XL.1P", { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
};

// Address: 0x00258F74
WORD * g_tagBufferSS = 0;

// Address: 0x00258F78
WORD * g_tagBufferS = 0;

// Address: 0x00258F7C
WORD * g_tagBufferM = 0;

// Address: 0x00258F80
WORD * g_tagBufferL = 0;

// Address: 0x00258F84
WORD * g_tagBufferXL = 0;
