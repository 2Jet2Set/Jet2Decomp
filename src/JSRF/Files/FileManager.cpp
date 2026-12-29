/* JSRF Decompilation: JSRF/Files/FileManager.cpp
What the graffiti menu and the missions read through FileManager: the graffiti images (Mark press or tex), the
menu's own files (Mark), Misc, and the .bin and the .dat of a mission.

g_combinedImage and g_customTagPixels are static, as nothing else uses them; the loops that copy them compile
differently for a global.
*/

#include <string.h>
#include "FileManager.hpp"
#include "../Graffiti/CGraffitiMenu.hpp"
#include "../Core/KeyframeAnimation.hpp" // CameraAnimFile
#include "../Core/CTextureSlots.hpp"
#include "Language.hpp"

extern char * g_peopleFileNames[2]; // the People file names, indexed by id
// Address: 0x00230D98
// Layout: stand-in (four bytes of the original's .bss that no code reads, between CEventPlayer's word and this
// object's first; whose they are is not known)
DWORD g_unusedWordA = 0;
// Address: 0x00230D9C
unsigned short g_graffitiSaveName[16] = {0};
// Address: 0x00230DBC
static DWORD * g_combinedImage = 0;
// Address: 0x00230DC0
static DWORD * g_customTagPixels = 0;
// Address: 0x00230DC4
DWORD * g_customTagFileBuf = 0;

// Address: 0x001EDE50
DWORD playerTagIDsPerChapter[11][4][5] = { { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 1, 0x1d, 0x39, 0x55, 0x71 }, { 2, 0x1e, 0x3a, 0x56, 0x72 }, { 3, 0x1f, 0x3b, 0x57, 0x73 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x8c, 0x8d, 0x8e, 0x8f, 0x90 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 3, 0x1f, 0x3b, 0x57, 0x73 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x8c, 0x8d, 0x8e, 0x8f, 0x90 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 3, 0x1f, 0x3b, 0x57, 0x73 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x8c, 0x8d, 0x8e, 0x8f, 0x90 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 3, 0x1f, 0x3b, 0x57, 0x73 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x8c, 0x8d, 0x8e, 0x8f, 0x90 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 0xd, 0x20, 0x41, 0x58, 0x75 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 1, 0x1d, 0x39, 0x55, 0x71 }, { 2, 0x1e, 0x3a, 0x56, 0x72 }, { 3, 0x1f, 0x3b, 0x57, 0x73 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x91, 0x92, 0x93, 0x94, 0x95 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 0xd, 0x20, 0x41, 0x58, 0x75 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x91, 0x92, 0x93, 0x94, 0x95 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 0xd, 0x20, 0x41, 0x58, 0x75 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x13, 0x2f, 0x4a, 0x59, 0x77 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 0xd, 0x20, 0x41, 0x58, 0x75 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 0x91, 0x92, 0x93, 0x94, 0x95 }, { 0x18, 0x34, 0x4d, 0x5a, 0x7c }, { 0xd, 0x20, 0x41, 0x58, 0x75 } }, { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 1, 0x1d, 0x39, 0x55, 0x71 }, { 2, 0x1e, 0x3a, 0x56, 0x72 }, { 3, 0x1f, 0x3b, 0x57, 0x73 } } };

// Address: 0x001EE1C0
char * g_chapterPressFileNames[11] = {
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_0.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_1.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_2.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_3.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_4.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_5.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_6.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_7.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_8.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_9.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXS_M.JTX"
};

// Address: 0x001EE1EC
char * g_chapterPressXlFileNames[11] = {
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx0.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx1.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx2.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx3.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx4.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx5.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx6.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx7.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx8.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSx9.JTX",
	"D:\\Media\\Mark\\PRESS\\JSRF_TEXSxM.JTX"
};

// Address: 0x001EE218
char * g_MarkPressTextFilenames[150] = {
	"A:\\Media\\Mark\\TEX\\grf_0_01.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_02.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_03.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_04.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_05.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_06.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_07.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_08.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_09.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_10.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_11.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_12.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_13.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_14.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_15.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_16.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_17.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_18.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_19.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_20.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_21.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_22.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_23.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_24.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_25.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_26.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_27.prs",
	"A:\\Media\\Mark\\TEX\\grf_0_28.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_01.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_02.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_03.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_04.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_05.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_06.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_07.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_08.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_09.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_10.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_11.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_12.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_13.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_14.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_15.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_16.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_17.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_18.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_19.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_20.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_21.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_22.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_23.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_24.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_25.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_26.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_27.prs",
	"A:\\Media\\Mark\\TEX\\grf_1_28.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_01.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_02.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_03.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_04.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_05.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_06.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_07.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_08.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_09.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_10.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_11.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_12.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_13.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_14.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_15.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_16.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_17.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_18.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_19.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_20.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_21.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_22.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_23.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_24.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_25.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_26.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_27.prs",
	"A:\\Media\\Mark\\TEX\\grf_2_28.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_01.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_02.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_03.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_04.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_05.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_06.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_07.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_08.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_09.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_10.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_11.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_12.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_13.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_14.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_15.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_16.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_17.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_18.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_19.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_20.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_21.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_22.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_23.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_24.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_25.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_26.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_27.prs",
	"A:\\Media\\Mark\\TEX\\grf_3_28.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_01.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_02.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_03.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_04.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_05.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_06.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_07.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_08.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_09.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_10.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_11.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_12.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_13.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_14.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_15.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_16.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_17.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_18.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_19.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_20.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_21.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_22.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_23.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_24.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_25.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_26.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_27.prs",
	"A:\\Media\\Mark\\TEX\\grf_4_28.prs",
	"A:\\Media\\Mark\\TEX\\rpolice_00_31.prs",
	"A:\\Media\\Mark\\TEX\\rpolice_01_31.prs",
	"A:\\Media\\Mark\\TEX\\rpolice_02_31.prs",
	"A:\\Media\\Mark\\TEX\\rpolice_03_31.prs",
	"A:\\Media\\Mark\\TEX\\rpolice_04_31.prs",
	"A:\\Media\\Mark\\TEX\\sai_00_00.prs",
	"A:\\Media\\Mark\\TEX\\sai_01_00.prs",
	"A:\\Media\\Mark\\TEX\\sai_02_00.prs",
	"A:\\Media\\Mark\\TEX\\sai_03_00.prs",
	"A:\\Media\\Mark\\TEX\\sai_04_00.prs"
};

// Address: 0x001EE470
UINT g_defaultTagIds[4][5] = { { 0, 0x1c, 0x38, 0x54, 0x70 }, { 1, 0x1d, 0x39, 0x55, 0x71 }, { 2, 0x1e, 0x3a, 0x56, 0x72 }, { 3, 0x1f, 0x3b, 0x57, 0x73 } };

// The width and height of each tag size, then a position (x, y) for each; no code reads it
struct TagLayout {
	UINT  sizes[5][2];
	float positions[5][2];
};
// Address: 0x001EE4C0
TagLayout g_tagLayout = {
	{ { 0x80, 0x80 }, { 0x80, 0x80 }, { 0x180, 0x100 }, { 0x200, 0x100 }, { 0x400, 0x100 } },
	{ { 896.0f, 0.0f }, { 896.0f, 128.0f }, { 512.0f, 0.0f } }
};

// Address: 0x001EE510
char * g_combinedImageFileNames[4] = {
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS1.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM1.JTX"
};

// Address: 0x001EE520
char * g_tagTextureFileNames[4] = {
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXS1.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM0.JTX",
	"Z:\\Media\\Mark\\DEFAULT\\JSRF_TEXM1.JTX"
};

// Address: 0x001EE530
static char * g_tagSaveFileNames[1] = { "\\save.dat" };

// Address: 0x001EE538
UINT g_tagFileLayouts[5][4] = { { 0x800, 0x10000, 0x8000, 0x4000 }, { 0x800, 0x10000, 0x8000, 0x4000 }, { 0xc00, 0x80000, 0x40000, 0x20000 }, { 0x1000, 0x80000, 0x40000, 0x20000 }, { 0x2000, 0x100000, 0x80000, 0x40000 } };

// Address: 0x001EE588
UINT g_tagDwordCounts[5] = { 0x4000, 0x4000, 0x18000, 0x20000, 0x40000 };

// Address: 0x001EE5A0
UINT g_tagRects[5][4] = { { 7, 0, 1, 1 }, { 7, 1, 1, 1 }, { 4, 0, 3, 2 }, { 0, 0, 4, 2 }, { 0, 0, 8, 2 } };
void FormatGraffitiName(int index);

// The steps of readMarkPressOrTex, in tagReadState: the finished images of a chapter, or those of the selected tags,
// which are put together. The XL tag has an image of its own.
enum eREADMARKPRESSORTEXPROGRESS {
	eREADMARKPRESSORTEXPROGRESS_READCHAPTER,
	eREADMARKPRESSORTEXPROGRESS_WRITECHAPTER,
	eREADMARKPRESSORTEXPROGRESS_READCHAPTERXL,
	eREADMARKPRESSORTEXPROGRESS_WRITECHAPTERXL,
	eREADMARKPRESSORTEXPROGRESS_READTAG,
	eREADMARKPRESSORTEXPROGRESS_COPYTAG,
	eREADMARKPRESSORTEXPROGRESS_WRITECOMBINED,
	eREADMARKPRESSORTEXPROGRESS_READTAGXL,
	eREADMARKPRESSORTEXPROGRESS_COPYTAGXL,
	eREADMARKPRESSORTEXPROGRESS_WRITECOMBINEDXL,
	eREADMARKPRESSORTEXPROGRESS_DONE
};

// Address: 0x0002D240
// Status: matching
BOOL FileManager::initMarkPressOrTex(UINT id) {
	this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READTAG;
	this->tagGangOrPlayer = 0;
	this->tagSize = eTAGTYPE_SS;
	this->tagGangCount = 4;
	this->tagFallbackUsed = 0;
	this->returnChapterNo = g_SaveData.GetReturnChapterNo();
	switch (id) {
	case 3:
	case 5:
	case 6:
		this->returnChapterNo = 10;
		this->tagImage.multiplayer = TRUE;
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READCHAPTER;
		for (UINT gang = 0; gang < this->tagGangCount; gang++) {
			for (UINT tag = 0; tag < 5; tag++) {
				g_SaveData.SetSelectedTag(gang, (eTAGTYPE)tag, playerTagIDsPerChapter[this->returnChapterNo][gang][tag], TRUE);
				g_SaveData.SetCustomTagSelected(gang, (eTAGTYPE)tag, FALSE, TRUE);
			}
		}
		break;
	case 1:
	case 2:
	case 4:
		this->tagImage.multiplayer = FALSE;
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READTAG;
		g_customTagPixels = new DWORD[1024 * 256];
		for (UINT gang = 1; gang < this->tagGangCount; gang++) {
			for (UINT tag = 0; tag < 5; tag++) {
				g_SaveData.SetSelectedTag(gang, (eTAGTYPE)tag, playerTagIDsPerChapter[this->returnChapterNo][gang][tag], FALSE);
				g_SaveData.SetCustomTagSelected(gang, (eTAGTYPE)tag, FALSE, FALSE);
			}
		}
		break;
	case 7:
		this->tagImage.multiplayer = TRUE;
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READTAG;
		this->tagGangCount = 4;
		g_customTagPixels = new DWORD[1024 * 256];
		break;
	default:
		this->tagImage.multiplayer = FALSE;
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READCHAPTER;
		for (UINT gang = 0; gang < this->tagGangCount; gang++) {
			for (UINT tag = 0; tag < 5; tag++) {
				g_SaveData.SetSelectedTag(gang, (eTAGTYPE)tag, playerTagIDsPerChapter[this->returnChapterNo][gang][tag], FALSE);
				g_SaveData.SetCustomTagSelected(gang, (eTAGTYPE)tag, FALSE, FALSE);
			}
		}
	}
	DWORD * buffer = new DWORD[1024 * 256];
	this->tagImage.done = 0;
	g_combinedImage = buffer;
	return TRUE;
}

// Address: 0x0002D460
// Status: matching
UINT FileManager::checkMarkPressOrTex(UINT id) {
	return this->tagImage.done;
}

// Address: 0x0002D470
// Status: matching
TagImageFile * FileManager::getMarkPressOrTex(UINT id, UINT y, UINT z) {
	return &this->tagImage;
}

// Address: 0x0002D480
// Status: matching
// Writes GRAFFITI and the three digits of index + 1, the name of a custom graffiti save, to
// g_graffitiSaveName.
void FormatGraffitiName(int index) {
	int number = index + 1;
	unsigned short hundreds;
	unsigned short tens;
	unsigned short ones;
	if (number >= 100) {
		hundreds = number / 100;
		tens = (number - number / 100 * 100) / 10;
		ones = number - number / 100 * 100 - tens * 10;
	} else {
		hundreds = 0;
		if (number >= 10) {
			tens = number / 10;
			ones = number - tens * 10;
		} else {
			tens = 0;
			ones = number & 0xF;
		}
	}
	g_graffitiSaveName[0] = 'G';
	g_graffitiSaveName[1] = 'R';
	g_graffitiSaveName[2] = 'A';
	g_graffitiSaveName[3] = 'F';
	g_graffitiSaveName[4] = 'F';
	g_graffitiSaveName[5] = 'I';
	g_graffitiSaveName[6] = 'T';
	g_graffitiSaveName[7] = 'I';
	g_graffitiSaveName[8] = hundreds + '0';
	g_graffitiSaveName[9] = tens + '0';
	g_graffitiSaveName[10] = ones + '0';
	g_graffitiSaveName[11] = 0;
}

// Address: 0x0002D570
// Status: matching
// Reads the custom graffiti save U:\<GRAFFITIxxx>\save.dat of tag id, checks its size, the signatures of the
// header and of the pixels and the letters JSRF, and copies the pixels to
// g_customTagPixels. TRUE when all is good.
BOOL FileManager::ReadCustomTagFile(UINT id) {
	char drive[] = "X:\\";
	drive[0] = 'U';
	FormatGraffitiName(id);
	char path[304];
	if (XCreateSaveGame(drive, g_graffitiSaveName, OPEN_EXISTING, 0, path, MAX_PATH) != ERROR_SUCCESS) {
		return FALSE;
	}
	for (int i = 0; i < 1; i++) {
		strcpy(path + strlen(path), g_tagSaveFileNames[i]);
	}
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	DWORD sizeHigh;
	DWORD size = GetFileSize(hFile, &sizeHigh);
	if (sizeHigh > 0) {
		CloseHandle(hFile);
		return FALSE;
	}
	if (size < 0x10) {
		CloseHandle(hFile);
		return FALSE;
	}
	BYTE header[16];
	memset(header, ' ', sizeof header);
	DWORD read;
	if (!ReadFile(hFile, header, sizeof header, &read, NULL)) {
		return FALSE;
	}
	UINT kind = header[0];
	if (size != g_tagFileLayouts[kind][1] + g_tagFileLayouts[kind][3] + g_tagFileLayouts[kind][2] + 0x37C + g_tagFileLayouts[kind][0]) {
		CloseHandle(hFile);
		return FALSE;
	}
	if (kind != this->tagSize) {
		CloseHandle(hFile);
		return FALSE;
	}
	LARGE_INTEGER distance;
	DWORD signatures[7][5];
	memset(signatures, 0, sizeof signatures);
	for (UINT i = 0; i < 7; i++) {
		if (!ReadFile(hFile, signatures[i], 0x14, &read, NULL)) {
			CloseHandle(hFile);
			return FALSE;
		}
	}
	distance.QuadPart = g_tagFileLayouts[kind][0];
	if (!SetFilePointerEx(hFile, distance, NULL, FILE_CURRENT)) {
		return FALSE;
	}
	distance.QuadPart = g_tagFileLayouts[kind][2];
	if (!SetFilePointerEx(hFile, distance, NULL, FILE_CURRENT)) {
		return FALSE;
	}
	distance.QuadPart = g_tagFileLayouts[kind][1];
	if (!SetFilePointerEx(hFile, distance, NULL, FILE_CURRENT)) {
		return FALSE;
	}
	g_customTagFileBuf = new DWORD[g_tagDwordCounts[kind]];
	if (!ReadFile(hFile, g_customTagFileBuf, g_tagFileLayouts[kind][3], &read, NULL)) {
		delete[] g_customTagFileBuf;
		return FALSE;
	}
	HANDLE hCalcSig = XCalculateSignatureBegin(0);
	if (hCalcSig == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	DWORD computed[5];
	if (XCalculateSignatureUpdate(hCalcSig, header, sizeof header) != ERROR_SUCCESS) {
		XCalculateSignatureEnd(hCalcSig, NULL);
		CloseHandle(hFile);
		return FALSE;
	}
	XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
	if (memcmp(signatures[0], computed, sizeof computed) != 0) {
		CloseHandle(hFile);
		return FALSE;
	}
	hCalcSig = XCalculateSignatureBegin(0);
	if (hCalcSig == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	if (XCalculateSignatureUpdate(hCalcSig, (BYTE *)g_customTagFileBuf, g_tagFileLayouts[kind][3]) != ERROR_SUCCESS) {
		XCalculateSignatureEnd(hCalcSig, NULL);
		CloseHandle(hFile);
		delete[] g_customTagFileBuf;
		return FALSE;
	}
	XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
	if (memcmp(signatures[4], computed, sizeof computed) != 0) {
		CloseHandle(hFile);
		delete[] g_customTagFileBuf;
		return FALSE;
	}
	CloseHandle(hFile);
	if (header[4] == 'J' && header[5] == 'S' && header[6] == 'R' && header[7] == 'F') {
		for (UINT i = 0; i < g_tagDwordCounts[kind]; i++) {
			g_customTagPixels[i] = g_customTagFileBuf[i];
		}
		delete[] g_customTagFileBuf;
		return TRUE;
	}
	delete[] g_customTagFileBuf;
	return FALSE;
}

// Address: 0x0002D8D0
// Status: matching
BOOL FileManager::WriteCombinedImage() {
	HANDLE hFile;
	if (this->tagImage.multiplayer == 0) {
		hFile = CreateFile(g_combinedImageFileNames[0], GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	} else {
		hFile = CreateFile(g_combinedImageFileNames[1], GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	}
	if (hFile == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	DWORD written;
	WriteFile(hFile, g_combinedImage, 0x100000, &written, NULL);
	CloseHandle(hFile);
	VirtualFree(this->tagImage.file, 0, MEM_RELEASE);
	return TRUE;
}

// Address: 0x0002D950
// Status: matching
BOOL FileManager::WriteCombinedXlImage() {
	HANDLE hFile;
	if (this->tagImage.multiplayer == 0) {
		hFile = CreateFile(g_combinedImageFileNames[2], GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	} else {
		hFile = CreateFile(g_combinedImageFileNames[3], GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	}
	if (hFile == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	DWORD written;
	WriteFile(hFile, g_combinedImage, 0x100000, &written, NULL);
	CloseHandle(hFile);
	VirtualFree(this->tagImage.file, 0, MEM_RELEASE);
	return TRUE;
}

// Address: 0x0002D9D0
// Status: matching
BOOL FileManager::WriteTagTexture(UINT index) {
	char path[256];
	wsprintf(path, g_tagTextureFileNames[index]);
	HANDLE hFile = CreateFile(path, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	DWORD written;
	WriteFile(hFile, this->tagImage.file, 0x100000, &written, NULL);
	CloseHandle(hFile);
	VirtualFree(this->tagImage.file, 0, MEM_RELEASE);
	return TRUE;
}

// Address: 0x0002DA70
// Status: matching
// Copies the pixels of one size of tag (its rectangle in g_tagRects, in blocks of 128 x 32) of a gang or a
// player into the 1024 pixels wide g_combinedImage.
void FileManager::CopyTagToImage(UINT size, UINT gang) {
	DWORD * file = (DWORD *)this->tagImage.file;
	UINT y = g_tagRects[size][1] + gang * 2;
	UINT w = g_tagRects[size][2];
	UINT h = g_tagRects[size][3];
	UINT x = g_tagRects[size][0];
	UINT n = 0;
	if (!g_SaveData.GetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer)) {
		for (UINT row = y * 32; row < (y + h) * 32; row++) {
			for (UINT col = x * 128; col < (x + w) * 128; col++) {
				g_combinedImage[row * 1024 + col] = file[n];
				n++;
			}
		}
		VirtualFree(this->tagImage.file, 0, MEM_RELEASE);
		return;
	}
	for (UINT row = y * 32; row < (y + h) * 32; row++) {
		for (UINT col = x * 128; col < (x + w) * 128; col++) {
			g_combinedImage[row * 1024 + col] = g_customTagPixels[n];
			n++;
		}
	}
}

// Cases 5 and 8 of readMarkPressOrTex: copy the tag just read into the combined image and step to the next size or gang.
// They are inlined in both arms of the custom-tag test: the standard arm keeps the code, and the custom arm is a stub
// that jumps back into it.
// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes, and the body written out in both arms takes the helper's copy out of the fold)
static __forceinline void copyTagStepSize(FileManager * self) {
	self->CopyTagToImage(self->tagSize, self->tagGangOrPlayer);
	self->tagReadState = 4;
	self->tagSize++;
	if (self->tagSize >= 4) {
		self->tagSize = 0;
		self->tagGangOrPlayer++;
		if (self->tagGangOrPlayer >= 4) {
			self->tagGangOrPlayer = 0;
			self->tagSize = 4;
			self->tagReadState = 6;
		}
	}
}
// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes, and the body written out in both arms takes the helper's copy out of the fold)
static __forceinline void copyTagStepGang(FileManager * self) {
	self->CopyTagToImage(self->tagSize, self->tagGangOrPlayer);
	self->tagReadState = 7;
	self->tagGangOrPlayer++;
	if (self->tagGangOrPlayer >= 4) {
		self->tagReadState = 9;
	}
}

// Address: 0x0002DBE0
// Status: matching
// Reads the graffiti press (or tex) images: for each tag size and gang or
// player it reads either the standard tag file or the custom one
// (ReadCustomTagFile), falling back to the default tag (and flagging the failure) when
// the custom one is bad, then copies it into the combined image and finally
// writes the images (WriteCombinedImage, WriteCombinedXlImage).
BOOL FileManager::readMarkPressOrTex() {
	char path[256];
	switch (this->tagReadState) {
	case eREADMARKPRESSORTEXPROGRESS_READCHAPTER:
		wsprintf(path, g_chapterPressFileNames[this->returnChapterNo]);
		if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
			goto fail;
		}
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_WRITECHAPTER;
	case eREADMARKPRESSORTEXPROGRESS_WRITECHAPTER:
		if (this->FinishRead()) {
			this->WriteTagTexture(this->tagImage.multiplayer << 1);
			this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READCHAPTERXL;
		}
		break;
	case eREADMARKPRESSORTEXPROGRESS_READCHAPTERXL:
		wsprintf(path, g_chapterPressXlFileNames[this->returnChapterNo]);
		if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
			goto fail;
		}
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_WRITECHAPTERXL;
	case eREADMARKPRESSORTEXPROGRESS_WRITECHAPTERXL:
		if (this->FinishRead()) {
			this->WriteTagTexture(this->tagImage.multiplayer * 2 + 1);
			this->tagReadState = eREADMARKPRESSORTEXPROGRESS_DONE;
			return FALSE;
		}
		break;
	case eREADMARKPRESSORTEXPROGRESS_READTAG: {
		DWORD tag = g_SaveData.GetSelectedTag(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer);
		if (!g_SaveData.GetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer)) {
			wsprintf(path, g_MarkPressTextFilenames[tag]);
			if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
				goto fail;
			}
		} else if (this->ReadCustomTagFile(tag) != 1) {
			this->tagFallbackUsed = TRUE;
			DWORD fallback = g_defaultTagIds[this->tagGangOrPlayer][this->tagSize];
			g_SaveData.SetSelectedTag(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, fallback, this->tagImage.multiplayer);
			g_SaveData.SetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, FALSE, this->tagImage.multiplayer);
			wsprintf(path, g_MarkPressTextFilenames[fallback]);
			if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
				this->AbandonRead();
				this->tagImage.done = TRUE;
				return TRUE;
			}
		}
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_COPYTAG;
	}
	case eREADMARKPRESSORTEXPROGRESS_COPYTAG:
		if (!g_SaveData.GetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer)) {
			if (!this->FinishRead()) {
				return FALSE;
			}
			copyTagStepSize(this);
		} else {
			copyTagStepSize(this);
		}
		break;
	case eREADMARKPRESSORTEXPROGRESS_WRITECOMBINED:
		this->WriteCombinedImage();
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_READTAGXL;
		return FALSE;
	case eREADMARKPRESSORTEXPROGRESS_READTAGXL: {
		DWORD tag = g_SaveData.GetSelectedTag(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer);
		if (!g_SaveData.GetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer)) {
			wsprintf(path, g_MarkPressTextFilenames[tag]);
			if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
				goto fail;
			}
		} else if (this->ReadCustomTagFile(tag) != 1) {
			this->tagFallbackUsed = TRUE;
			DWORD fallback = g_defaultTagIds[this->tagGangOrPlayer][this->tagSize];
			g_SaveData.SetSelectedTag(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, fallback, this->tagImage.multiplayer);
			g_SaveData.SetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, FALSE, this->tagImage.multiplayer);
			wsprintf(path, g_MarkPressTextFilenames[fallback]);
			if (!this->BeginReadFromPath(path, &this->tagImage.file)) {
				this->AbandonRead();
				this->tagImage.done = TRUE;
				return TRUE;
			}
		}
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_COPYTAGXL;
	}
	case eREADMARKPRESSORTEXPROGRESS_COPYTAGXL:
		if (!g_SaveData.GetCustomTagSelected(this->tagGangOrPlayer, (eTAGTYPE)this->tagSize, this->tagImage.multiplayer)) {
			if (!this->FinishRead()) {
				return FALSE;
			}
			copyTagStepGang(this);
		} else {
			copyTagStepGang(this);
		}
		break;
	case eREADMARKPRESSORTEXPROGRESS_WRITECOMBINEDXL:
		this->WriteCombinedXlImage();
		this->tagReadState = eREADMARKPRESSORTEXPROGRESS_DONE;
	case eREADMARKPRESSORTEXPROGRESS_DONE:
		g_lpActMan->SetGlobal(eGLOBAL_MARKDEFAULTLOADED, 0);
		if (g_combinedImage != NULL) {
			delete[] g_combinedImage;
			g_combinedImage = NULL;
		}
		if (g_customTagPixels != NULL) {
			delete[] g_customTagPixels;
			g_customTagPixels = NULL;
		}
		if (this->tagFallbackUsed != 0) {
			showUnableToLoadGraffiti(-1);
		}
		this->tagImage.done = TRUE;
		return TRUE;
	}
	return FALSE;

fail:
	this->AbandonRead();
	this->tagImage.done = TRUE;
	this->tagFallbackUsed = TRUE;
	return TRUE;
}

// The steps of readMark, in markReadState
enum eREADMARKPROGRESS {
	eREADMARKPROGRESS_READLISTBIN,
	eREADMARKPROGRESS_PARSELISTBIN,
	eREADMARKPROGRESS_READLISTDAT,
	eREADMARKPROGRESS_PARSELISTDAT,
	eREADMARKPROGRESS_READMODELBIN,
	eREADMARKPROGRESS_PARSEMODELBIN,
	eREADMARKPROGRESS_READMODELDAT,
	eREADMARKPROGRESS_PARSEMODELDAT,
	eREADMARKPROGRESS_READWALLBIN,
	eREADMARKPROGRESS_PARSEWALLBIN,
	eREADMARKPROGRESS_READWALLDAT,
	eREADMARKPROGRESS_PARSEWALLDAT,
	eREADMARKPROGRESS_READKEYBOARD1BIN,
	eREADMARKPROGRESS_PARSEKEYBOARD1BIN,
	eREADMARKPROGRESS_READKEYBOARD2BIN,
	eREADMARKPROGRESS_PARSEKEYBOARD2BIN,
	eREADMARKPROGRESS_READKEYBOARD1DAT,
	eREADMARKPROGRESS_PARSEKEYBOARD1DAT,
	eREADMARKPROGRESS_READFONT1BIN,
	eREADMARKPROGRESS_PARSEFONT1BIN,
	eREADMARKPROGRESS_READFONT1DAT,
	eREADMARKPROGRESS_PARSEFONT1DAT,
	eREADMARKPROGRESS_READTEXTURES,
	eREADMARKPROGRESS_PARSETEXTURES,
	eREADMARKPROGRESS_READMOTIONS,
	eREADMARKPROGRESS_PARSEMOTIONS,
	eREADMARKPROGRESS_READCAMERAS,
	eREADMARKPROGRESS_PARSECAMERAS,
	eREADMARKPROGRESS_DONE
};

// Address: 0x0002E170
// Status: matching
BOOL FileManager::initMark(UINT id) {
	this->markReadState = eREADMARKPROGRESS_READLISTBIN;
	this->mark.read = FALSE;
	return TRUE;
}

// Address: 0x0002E190
// Status: matching
BOOL FileManager::checkMark(UINT id) {
	return this->mark.read;
}

// Address: 0x0002E1A0
// Status: matching
MarkFile * FileManager::getMark(UINT id, UINT y, UINT z) {
	if (this->mark.read != 0) {
		return &this->mark;
	}
	return NULL;
}

// Address: 0x0002E1C0
// Status: matching
void FileManager::BuildListModels(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		if (cur->size > 0) {
			FileSection * sub = SECTION_DATA(FileSection, file, cur);
			ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, file, cur)->first;
			RelocateModel(sub, data);
			menu->listModels[i] = new CModel;
			if (i != 0 && i != 2 && i != 3 && i != 4 && i != 5 && i != 6 && (i < 0x19 || i > 0x34)) {
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_PLAINSHADERS, TRUE);
				menu->listModels[i]->alphaOverride = 1.0f;
			}
			menu->listModels[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
			menu->listModels[i]->partTextures = menu->listKeys[i];
		} else {
			menu->listModels[i] = NULL;
		}
	}
}

// Address: 0x0002E2F0
// Status: matching
void FileManager::SetListBins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->listKeys;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E350
// Status: matching
void FileManager::BuildModels(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		if (cur->size > 0) {
			FileSection * sub = SECTION_DATA(FileSection, file, cur);
			ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, file, cur)->first;
			RelocateModel(sub, data);
			menu->models[i] = new CModel;
			if (i < 0x5E && i != 0x30) {
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_PLAINSHADERS, TRUE);
				menu->models[i]->alphaOverride = 1.0f;
			}
			menu->models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
			menu->models[i]->partTextures = menu->modelKeys[i];
		} else {
			menu->models[i] = NULL;
		}
	}
}

// Address: 0x0002E460
// Status: matching
void FileManager::SetModelBins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->modelKeys;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E4C0
// Status: matching
void FileManager::BuildWallModels(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		if (cur->size > 0) {
			FileSection * sub = SECTION_DATA(FileSection, file, cur);
			ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, file, cur)->first;
			RelocateModel(sub, data);
			menu->wallModels[i] = new CModel;
			if (i == 9 || i == 10 || i == 11) {
				SET_MODEL_FLAG(menu->wallModels[i], eMODELFLAG_PLAINSHADERS, TRUE);
				menu->wallModels[i]->alphaOverride = 1.0f;
			}
			menu->wallModels[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
			menu->wallModels[i]->partTextures = menu->wallKeys[i];
		} else {
			menu->wallModels[i] = NULL;
		}
	}
}

// Address: 0x0002E5D0
// Status: matching
void FileManager::SetWallBins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->wallKeys;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E630
// Status: matching
void FileManager::BuildKeyboard1Models(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		if (cur->size > 0) {
			FileSection * sub = SECTION_DATA(FileSection, file, cur);
			ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, file, cur)->first;
			RelocateModel(sub, data);
			menu->keyboard[i] = new CModel;
			SET_MODEL_FLAG(menu->keyboard[i], eMODELFLAG_PLAINSHADERS, TRUE);
			menu->keyboard[i]->alphaOverride = 1.0f;
			menu->keyboard[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
			menu->keyboard[i]->partTextures = menu->keyboardKeysA[i];
		} else {
			menu->keyboard[i] = NULL;
		}
	}
}

// Address: 0x0002E740
// Status: matching
void FileManager::SetKeyboard1Bins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->keyboardKeysA;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E7A0
// Status: matching
void FileManager::SetKeyboard2Bins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->keyboardKeysB;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E800
// Status: matching
void FileManager::BuildFont1Models(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		if (cur->size > 0) {
			FileSection * section = SECTION_DATA(FileSection, file, cur);
			ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, file, cur)->first;
			RelocateModel(section, data);
			menu->font1Models[i] = new CModel;
			SET_MODEL_FLAG(menu->font1Models[i], eMODELFLAG_OUTLINED, TRUE);
			menu->font1Models[i]->outlineWidth = 0.04f;
			menu->font1Models[i]->outlineDepth = 0.08f;
			menu->font1Models[i]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, data);
			menu->font1Models2[i] = new CModel;
			SET_MODEL_FLAG(menu->font1Models2[i], eMODELFLAG_PLAINSHADERS, TRUE);
			menu->font1Models2[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
			menu->font1Models[i]->partTextures = menu->font1Keys[i];
			SET_MODEL_FLAG(menu->font1Models[i], eMODELFLAG_LIT, FALSE);
		} else {
			menu->font1Models[i] = NULL;
		}
	}
}

// Address: 0x0002E970
// Status: matching
void FileManager::SetFont1Bins(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		UINT ** out = menu->font1Keys;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				*out = SECTION_DATA(UINT, file, cur);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002E9D0
// Status: matching
// Takes the textures of the menu from their file: four single ones, then the entries 0x27 to 0x76, 0x77 to
// 0xC6 and the rest as arrays.
void FileManager::ParseMarkTextures(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	menu->backgroundTextures[3] = -1;
	menu->backgroundTextures[0] = -1;
	menu->backgroundTextures[1] = -1;
	menu->backgroundTextures[2] = -1;
	for (UINT n = 0; n < 80; n++) {
		menu->textures2[n] = -1;
		menu->textures1[n] = -1;
	}
	for (UINT n = 0; n < 14; n++) {
		menu->textures3[n] = -1;
	}
	for (UINT n = 0; n < 80; n++) {
		menu->textures5[n] = -1;
	}
	UINT i = 0;
	if (file->count > 0) {
		UINT * out764 = menu->textures5;
		UINT * out5DC = menu->textures2;
		UINT * out49C = menu->textures1;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			switch (i) {
			case 1:
				if (cur->size > 0) {
					menu->backgroundTextures[3] = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
				}
				break;
			case 0x1A:
				if (cur->size > 0) {
					menu->backgroundTextures[0] = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
				}
				break;
			case 0xD:
				if (cur->size > 0) {
					menu->backgroundTextures[1] = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
				}
				break;
			case 0x25:
				if (cur->size > 0) {
					menu->backgroundTextures[2] = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
				}
				break;
			default:
				if (cur->size > 0) {
					if (i >= 0x27 && i <= 0x76) {
						*out5DC = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
						out5DC++;
					} else if (i >= 0x77 && i <= 0xC6) {
						*out49C = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
						out49C++;
					} else {
						*out764 = g_textureSlots.ParseTexture(SECTION_DATA(void, file, cur));
						out764++;
					}
				}
			}
			i++;
		} while (i < file->count);
	}
}

// Address: 0x0002EBE0
// Status: matching
void FileManager::SetMotionDat(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	UINT i = 0;
	FileSectionEntry * entry = &file->first;
	if (file->count > 0) {
		Motion ** out = menu->motionDat;
		do {
			FileSectionEntry * cur = entry;
			entry = NEXT_ENTRY(file, cur);
			if (cur->size > 0) {
				Motion * data = SECTION_DATA(Motion, file, cur);
				*out = data;
				RelocateMotion(data);
			} else {
				*out = NULL;
			}
			i++;
			out++;
		} while (i < file->count);
	}
}

// Address: 0x0002EC50
// Status: matching
void FileManager::SetCameraDat(FileSection * file) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * cur = entry;
		entry = NEXT_ENTRY(file, cur);
		switch (i) {
		case 0:
			if (cur->size > 0) {
				menu->cameraDat0 = &SECTION_DATA(CameraBlockFile, file, cur)->camera;
				menu->cameraDat0->position.z *= -1.0f;
				menu->cameraDat0->target.z *= -1.0f;
				menu->cameraDat0->nearZ *= -1.0f;
				menu->cameraDat0->farZ *= -1.0f;
			} else {
				menu->cameraDat0 = NULL;
			}
			break;
		case 1:
			if (cur->size > 0) {
				menu->cameraDat1 = &SECTION_DATA(CameraAnimFile, file, cur)->anim;
				RelocateCameraMotion(menu->cameraDat1);
			} else {
				menu->cameraDat1 = NULL;
			}
		}
	}
}

// Address: 0x0002ED30
// Status: matching
// Reads the files of the graffiti menu (A:\Media\Mark), one step a call: each state starts a read, waits for
// it and hands the file to its loader.
BOOL FileManager::readMark() {
	char path[256];
	switch (this->markReadState) {
	case eREADMARKPROGRESS_READLISTBIN:
		switch (g_Language.Get()) {
		case eLANGUAGE_JA:
			wsprintf(path, "A:\\Media\\Mark\\List_jpn.bin");
			break;
		case eLANGUAGE_EN:
			wsprintf(path, "A:\\Media\\Mark\\List_eng.bin");
			break;
		case eLANGUAGE_FR:
			wsprintf(path, "A:\\Media\\Mark\\List_frn.bin");
			break;
		case eLANGUAGE_DE:
			wsprintf(path, "A:\\Media\\Mark\\List_ger.bin");
			break;
		case eLANGUAGE_ES:
			wsprintf(path, "A:\\Media\\Mark\\List_spa.bin");
			break;
		}
		if (!this->BeginReadFromPath(path, (void **)&this->mark.listBin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSELISTBIN;
	case eREADMARKPROGRESS_PARSELISTBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetListBins(this->mark.listBin);
		this->markReadState = eREADMARKPROGRESS_READLISTDAT;
	case eREADMARKPROGRESS_READLISTDAT:
		switch (g_Language.Get()) {
		case eLANGUAGE_JA:
			wsprintf(path, "A:\\Media\\Mark\\List_jpn.dat");
			break;
		case eLANGUAGE_EN:
			wsprintf(path, "A:\\Media\\Mark\\List_eng.dat");
			break;
		case eLANGUAGE_FR:
			wsprintf(path, "A:\\Media\\Mark\\List_frn.dat");
			break;
		case eLANGUAGE_DE:
			wsprintf(path, "A:\\Media\\Mark\\List_ger.dat");
			break;
		case eLANGUAGE_ES:
			wsprintf(path, "A:\\Media\\Mark\\List_spa.dat");
			break;
		}
		if (!this->BeginReadFromPath(path, (void **)&this->listDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSELISTDAT;
	case eREADMARKPROGRESS_PARSELISTDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildListModels(this->listDat);
		this->markReadState = eREADMARKPROGRESS_READMODELBIN;
	case eREADMARKPROGRESS_READMODELBIN:
		wsprintf(path, "A:\\Media\\Mark\\model.bin");
		if (!this->BeginReadFromPath(path, (void **)&this->mark.modelBin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEMODELBIN;
	case eREADMARKPROGRESS_PARSEMODELBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetModelBins(this->mark.modelBin);
		this->markReadState = eREADMARKPROGRESS_READMODELDAT;
	case eREADMARKPROGRESS_READMODELDAT:
		wsprintf(path, "A:\\Media\\Mark\\model.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->modelDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEMODELDAT;
	case eREADMARKPROGRESS_PARSEMODELDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildModels(this->modelDat);
		this->markReadState = eREADMARKPROGRESS_READWALLBIN;
	case eREADMARKPROGRESS_READWALLBIN:
		wsprintf(path, "A:\\Media\\Mark\\Wall.bin");
		if (!this->BeginReadFromPath(path, (void **)&this->mark.wallBin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEWALLBIN;
	case eREADMARKPROGRESS_PARSEWALLBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetWallBins(this->mark.wallBin);
		this->markReadState = eREADMARKPROGRESS_READWALLDAT;
	case eREADMARKPROGRESS_READWALLDAT:
		wsprintf(path, "A:\\Media\\Mark\\Wall.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->wallDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEWALLDAT;
	case eREADMARKPROGRESS_PARSEWALLDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildWallModels(this->wallDat);
		this->markReadState = eREADMARKPROGRESS_READKEYBOARD1BIN;
	case eREADMARKPROGRESS_READKEYBOARD1BIN:
		wsprintf(path, "A:\\Media\\Mark\\keyboard1.bin");
		if (!this->BeginReadFromPath(path, (void **)&this->mark.keyboard1Bin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEKEYBOARD1BIN;
	case eREADMARKPROGRESS_PARSEKEYBOARD1BIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetKeyboard1Bins(this->mark.keyboard1Bin);
		this->markReadState = eREADMARKPROGRESS_READKEYBOARD2BIN;
	case eREADMARKPROGRESS_READKEYBOARD2BIN:
		wsprintf(path, "A:\\Media\\Mark\\keyboard2.bin");
		if (!this->BeginReadFromPath(path, (void **)&this->mark.keyboard2Bin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEKEYBOARD2BIN;
	case eREADMARKPROGRESS_PARSEKEYBOARD2BIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetKeyboard2Bins(this->mark.keyboard2Bin);
		this->markReadState = eREADMARKPROGRESS_READKEYBOARD1DAT;
	case eREADMARKPROGRESS_READKEYBOARD1DAT:
		wsprintf(path, "A:\\Media\\Mark\\keyboard1.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->keyboard1Dat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEKEYBOARD1DAT;
	case eREADMARKPROGRESS_PARSEKEYBOARD1DAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildKeyboard1Models(this->keyboard1Dat);
		this->markReadState = eREADMARKPROGRESS_READFONT1BIN;
	case eREADMARKPROGRESS_READFONT1BIN:
		wsprintf(path, "A:\\Media\\Mark\\font1.bin");
		if (!this->BeginReadFromPath(path, (void **)&this->mark.font1Bin)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEFONT1BIN;
	case eREADMARKPROGRESS_PARSEFONT1BIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetFont1Bins(this->mark.font1Bin);
		this->markReadState = eREADMARKPROGRESS_READFONT1DAT;
	case eREADMARKPROGRESS_READFONT1DAT:
		wsprintf(path, "A:\\Media\\Mark\\font1.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->font1Dat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEFONT1DAT;
	case eREADMARKPROGRESS_PARSEFONT1DAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->BuildFont1Models(this->font1Dat);
		this->markReadState = eREADMARKPROGRESS_READTEXTURES;
	case eREADMARKPROGRESS_READTEXTURES:
		switch (g_Language.Get()) {
		case eLANGUAGE_JA:
			wsprintf(path, "A:\\Media\\Mark\\tex_jpn.dat");
			break;
		case eLANGUAGE_EN:
			wsprintf(path, "A:\\Media\\Mark\\tex_eng.dat");
			break;
		case eLANGUAGE_FR:
			wsprintf(path, "A:\\Media\\Mark\\tex_frn.dat");
			break;
		case eLANGUAGE_DE:
			wsprintf(path, "A:\\Media\\Mark\\tex_ger.dat");
			break;
		case eLANGUAGE_ES:
			wsprintf(path, "A:\\Media\\Mark\\tex_spa.dat");
			break;
		}
		if (!this->BeginReadFromPath(path, (void **)&this->texDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSETEXTURES;
	case eREADMARKPROGRESS_PARSETEXTURES:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParseMarkTextures(this->texDat);
		if (this->texDat != NULL) {
			virtualFree(this->texDat);
			this->texDat = NULL;
		}
		this->markReadState = eREADMARKPROGRESS_READMOTIONS;
	case eREADMARKPROGRESS_READMOTIONS:
		wsprintf(path, "A:\\Media\\Mark\\motion.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->motionDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSEMOTIONS;
	case eREADMARKPROGRESS_PARSEMOTIONS:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetMotionDat(this->motionDat);
		this->markReadState = eREADMARKPROGRESS_READCAMERAS;
	case eREADMARKPROGRESS_READCAMERAS:
		wsprintf(path, "A:\\Media\\Mark\\camera.dat");
		if (!this->BeginReadFromPath(path, (void **)&this->cameraDat)) {
			return FALSE;
		}
		this->markReadState = eREADMARKPROGRESS_PARSECAMERAS;
	case eREADMARKPROGRESS_PARSECAMERAS:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->SetCameraDat(this->cameraDat);
		this->markReadState = eREADMARKPROGRESS_DONE;
	case eREADMARKPROGRESS_DONE:
		this->mark.read = TRUE;
		return TRUE;
	default:
		return FALSE;
	}
}

// Address: 0x0002F420
// Status: matching
// Frees the Mark files that readMark keeps (texDat was freed by readMark
// itself).
void FileManager::freeMark(UINT id) {
	this->mark.read = FALSE;
	if (this->mark.listBin != NULL) {
		VirtualFree(this->mark.listBin, 0, MEM_RELEASE);
		this->mark.listBin = NULL;
	}
	if (this->listDat != NULL) {
		VirtualFree(this->listDat, 0, MEM_RELEASE);
		this->listDat = NULL;
	}
	if (this->mark.modelBin != NULL) {
		VirtualFree(this->mark.modelBin, 0, MEM_RELEASE);
		this->mark.modelBin = NULL;
	}
	if (this->modelDat != NULL) {
		VirtualFree(this->modelDat, 0, MEM_RELEASE);
		this->modelDat = NULL;
	}
	if (this->mark.wallBin != NULL) {
		VirtualFree(this->mark.wallBin, 0, MEM_RELEASE);
		this->mark.wallBin = NULL;
	}
	if (this->wallDat != NULL) {
		VirtualFree(this->wallDat, 0, MEM_RELEASE);
		this->wallDat = NULL;
	}
	if (this->mark.keyboard1Bin != NULL) {
		VirtualFree(this->mark.keyboard1Bin, 0, MEM_RELEASE);
		this->mark.keyboard1Bin = NULL;
	}
	if (this->mark.keyboard2Bin != NULL) {
		VirtualFree(this->mark.keyboard2Bin, 0, MEM_RELEASE);
		this->mark.keyboard2Bin = NULL;
	}
	if (this->keyboard1Dat != NULL) {
		VirtualFree(this->keyboard1Dat, 0, MEM_RELEASE);
		this->keyboard1Dat = NULL;
	}
	if (this->mark.font1Bin != NULL) {
		VirtualFree(this->mark.font1Bin, 0, MEM_RELEASE);
		this->mark.font1Bin = NULL;
	}
	if (this->font1Dat != NULL) {
		VirtualFree(this->font1Dat, 0, MEM_RELEASE);
		this->font1Dat = NULL;
	}
	if (this->motionDat != NULL) {
		VirtualFree(this->motionDat, 0, MEM_RELEASE);
		this->motionDat = NULL;
	}
	if (this->cameraDat != NULL) {
		VirtualFree(this->cameraDat, 0, MEM_RELEASE);
		this->cameraDat = NULL;
	}
}

// The steps of readMisc, in miscReadState
enum eREADMISCPROGRESS {
	eREADMISCPROGRESS_READBIN,
	eREADMISCPROGRESS_PARSEBIN,
	eREADMISCPROGRESS_READDAT,
	eREADMISCPROGRESS_PARSEDAT,
	eREADMISCPROGRESS_DONE
};

// Address: 0x0002F5A0
// Status: matching
BOOL FileManager::initMisc(UINT id) {
	if (this->miscFiles != NULL) {
		this->miscReadState = eREADMISCPROGRESS_DONE;
		return TRUE;
	}
	this->miscFilesLoading = new MiscFiles;
	memset(this->miscFilesLoading, 0, sizeof(MiscFiles));
	this->miscReadState = eREADMISCPROGRESS_READBIN;
	return TRUE;
}

// Address: 0x0002F5F0
// Status: matching
BOOL FileManager::checkMisc(UINT id) {
	return this->miscFiles != NULL;
}

// Address: 0x0002F600
// Status: matching
void * FileManager::getMisc(UINT id, UINT y, UINT z) {
	MiscFiles * misc = this->miscFiles;
	if (misc != NULL) {
		switch (y) {
		case eMISCDATA_TEXTURE:
			switch (z) {
			case eTEXTUREKEY_CHARACTERLIGHT:
				return (void *)eTEXTUREKEY_MARK2;
			case eTEXTUREKEY_STAGELIGHT:
				return (void *)eTEXTUREKEY_MARK1;
			}
			return (void *)misc->textureKeysFirst[z];
		case eMISCDATA_MODEL:
			return misc->models[z];
		case eMISCDATA_GIZAMODEL:
			return misc->gizaModels[z];
		case eMISCDATA_SHADOWMODEL:
			return misc->shadowModels[z];
		case eMISCDATA_MOTION:
			return misc->motions[z];
		case eMISCDATA_CAMERAMOTION:
			return misc->cameraMotions[z];
		}
	}
	return NULL;
}

// Address: 0x0002F6B0
// Status: matching
void FileManager::ParseMiscBin(FileSection * file, MiscFiles * misc) {
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		switch (i) {
		case 0:
			if (entry->size != 0) {
				FileSection * section = SECTION_DATA(FileSection, file, entry);
				FileSectionEntry * e = &section->first;
				UINT j = 0;
				if (section->count > 0) {
					Motion ** out = misc->motions;
					do {
						if (j >= 9) {
							break;
						}
						if (e->size != 0) {
							Motion * data = SECTION_DATA(Motion, section, e);
							RelocateMotion(data);
							*out = data;
						}
						e = NEXT_ENTRY(section, e);
						j++;
						out++;
					} while (j < section->count);
				}
			}
			break;
		case 1:
			if (entry->size != 0) {
				FileSection * section = SECTION_DATA(FileSection, file, entry);
				FileSectionEntry * e = &section->first;
				UINT j = 0;
				if (section->count > 0) {
					CameraAnim ** out = misc->cameraMotions;
					do {
						if (j >= 5) {
							break;
						}
						if (e->size != 0) {
							CameraAnim * data = &SECTION_DATA(CameraAnimFile, section, e)->anim;
							RelocateCameraMotion(data);
							*out = data;
						}
						e = NEXT_ENTRY(section, e);
						j++;
						out++;
					} while (j < section->count);
				}
			}
		}
		entry = NEXT_ENTRY(file, entry);
	}
}

// Address: 0x0002F7F0
// Status: matching
// Makes the textures and models of Misc.dat, a section for each kind. A section stops at the number of entries its
// table has room for.
void FileManager::ParseMiscDat(FileSection * file, MiscFiles * misc) {
	UINT j;
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		switch (i) {
		case 0:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 3) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset;
						misc->textureKeysFirst[j] = g_textureSlots.ParseTexture(data);
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 1:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 10) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset;
						misc->textures[j] = g_textureSlots.ParseTexture(data);
					}
					misc->textureCount++;
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 2:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 18) {
						break;
					}
					if (e->size != 0) {
						misc->partTextures[j] = (UINT *)operator new(e->size);
						memcpy(misc->partTextures[j], (BYTE *)section + e->offset, e->size);
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 3:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 18) {
						break;
					}
					if (e->size != 0) {
						FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
						ModelNode * data = (ModelNode *)&sub->first;
						RelocateModel(sub, data);
						this->miscFilesLoading->models[j] = new CModel;
						SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_CULLED, TRUE);
						this->miscFilesLoading->models[j]->stage1Key = TextureKeyForKind(0);
						this->miscFilesLoading->models[j]->partTextures = this->miscFilesLoading->partTextures[j];
						// equal cases are written out: VC7 makes the jump table of the original from twelve bodies on
						switch (j) {
						case 0:
							this->miscFilesLoading->models[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 1:
							this->miscFilesLoading->models[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 3:
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 4:
							SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_SKINNED, TRUE);
							this->miscFilesLoading->models[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
							break;
						case 5:
							SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_SKINNED, TRUE);
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
							break;
						case 6:
						case 7:
						case 8:
						case 9:
						case 10:
							SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_SKINNED, TRUE);
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
							break;
						case 0xB:
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 0xC:
						case 0xD:
						case 0xE:
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 0x10:
							SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_SKINNED, TRUE);
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
							break;
						case 0x11:
							SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_PLAINSHADERS, TRUE);
						case 0xF:
							this->miscFilesLoading->models[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->models[j]->drawMode = eMODELDRAW_BYMATERIAL;
							break;
						case 2:
						default:
							this->miscFilesLoading->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							break;
						}
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 4:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 1) {
						break;
					}
					if (e->size != 0) {
						misc->gizaPartTextures[j] = (UINT *)operator new(e->size);
						memcpy(misc->gizaPartTextures[j], (BYTE *)section + e->offset, e->size);
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 5:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 1) {
						break;
					}
					if (e->size != 0) {
						FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
						ModelNode * data = (ModelNode *)&sub->first;
						RelocateModel(sub, data);
						this->miscFilesLoading->gizaModels[j] = new CGizaModel;
						// a defect without effect, here and in section 7: the flag goes to models[0], which has it
						SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_CULLED, TRUE);
						switch (j) {
						case 0:
							this->miscFilesLoading->gizaModels[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->gizaModels[j]->partTextures = this->miscFilesLoading->gizaPartTextures[j];
							this->miscFilesLoading->gizaModels[j]->stage1Key = TextureKeyForKind(j);
						}
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 6:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 1) {
						break;
					}
					if (e->size != 0) {
						misc->shadowPartTextures[j] = (UINT *)operator new(e->size);
						memcpy(misc->shadowPartTextures[j], (BYTE *)section + e->offset, e->size);
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 7:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (j = 0; j < section->count; j++) {
					if (j >= 1) {
						break;
					}
					if (e->size != 0) {
						FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
						ModelNode * data = (ModelNode *)&sub->first;
						RelocateModel(sub, data);
						this->miscFilesLoading->shadowModels[j] = new CShadowModel;
						SET_MODEL_FLAG(this->miscFilesLoading->models[j], eMODELFLAG_CULLED, TRUE);
						switch (j) {
						case 0:
							SET_MODEL_FLAG(this->miscFilesLoading->shadowModels[j], eMODELFLAG_SKINNED, TRUE);
							this->miscFilesLoading->shadowModels[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
							this->miscFilesLoading->shadowModels[j]->partTextures = misc->shadowPartTextures[j];
						}
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
		}
		entry = (FileSectionEntry *)((BYTE *)file + entry->next);
	}
}

// Address: 0x00030120
// Status: matching
// Reads D:\Media\Misc\Misc.bin into the table being built, relocates it,
// reads Misc.dat, fills the table from it and makes it the table in use.
BOOL FileManager::readMisc() {
	switch (this->miscReadState) {
	case eREADMISCPROGRESS_READBIN:
		if (!this->BeginReadFromPath("D:\\Media\\Misc\\Misc.bin", (void **)&this->miscFilesLoading->fileBuf)) {
			return FALSE;
		}
		this->miscReadState = eREADMISCPROGRESS_PARSEBIN;
	case eREADMISCPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParseMiscBin(this->miscFilesLoading->fileBuf, this->miscFilesLoading);
		this->miscReadState = eREADMISCPROGRESS_READDAT;
	case eREADMISCPROGRESS_READDAT:
		if (!this->BeginReadFromPath("D:\\Media\\Misc\\Misc.dat", (void **)&this->miscDat)) {
			return FALSE;
		}
		this->miscReadState = eREADMISCPROGRESS_PARSEDAT;
	case eREADMISCPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParseMiscDat(this->miscDat, this->miscFilesLoading);
		VirtualFree(this->miscDat, 0, MEM_RELEASE);
		this->miscDat = NULL;
		this->miscFiles = this->miscFilesLoading;
		this->miscFilesLoading = NULL;
		this->miscReadState = eREADMISCPROGRESS_DONE;
	case eREADMISCPROGRESS_DONE:
		return TRUE;
	default:
		return FALSE;
	}
}

// Address: 0x00030230
// Status: matching
// Frees the Misc table being built (miscFilesLoading) and the one in use
// (miscFiles): the textures, the copies of the data, the models, Misc.bin
// and the table itself, and Misc.dat.
void FileManager::freeMisc(UINT id) {
	UINT k;

	if (this->miscFilesLoading != NULL) {
		for (k = 0; k < 3; k++) {
			if (this->miscFilesLoading->textureKeysFirst[k] != 0) {
				g_textureSlots.ReleaseTexture(this->miscFilesLoading->textureKeysFirst[k]);
			}
		}
		for (k = 0; k < this->miscFilesLoading->textureCount; k++) {
			if (this->miscFilesLoading->textures[k] != 0) {
				g_textureSlots.ReleaseTexture(this->miscFilesLoading->textures[k]);
			}
		}
		this->miscFilesLoading->textureCount = 0;
		for (k = 0; k < 18; k++) {
			if (this->miscFilesLoading->partTextures[k] != NULL) {
				operator delete(this->miscFilesLoading->partTextures[k]);
			}
			if (this->miscFilesLoading->models[k] != NULL) {
				delete this->miscFilesLoading->models[k];
			}
		}
		if (this->miscFilesLoading->fileBuf != NULL) {
			VirtualFree(this->miscFilesLoading->fileBuf, 0, MEM_RELEASE);
		}
		operator delete(this->miscFilesLoading);
		this->miscFilesLoading = NULL;
	}
	if (this->miscDat != NULL) {
		VirtualFree(this->miscDat, 0, MEM_RELEASE);
		this->miscDat = NULL;
	}
	if (this->miscFiles != NULL) {
		for (k = 0; k < 3; k++) {
			if (this->miscFiles->textureKeysFirst[k] != 0) {
				g_textureSlots.ReleaseTexture(this->miscFiles->textureKeysFirst[k]);
			}
		}
		for (k = 0; k < this->miscFiles->textureCount; k++) {
			if (this->miscFiles->textures[k] != 0) {
				g_textureSlots.ReleaseTexture(this->miscFiles->textures[k]);
			}
		}
		this->miscFiles->textureCount = 0;
		for (k = 0; k < 18; k++) {
			if (this->miscFiles->partTextures[k] != NULL) {
				operator delete(this->miscFiles->partTextures[k]);
			}
			if (this->miscFiles->models[k] != NULL) {
				delete this->miscFiles->models[k];
			}
		}
		for (k = 0; k < 1; k++) {
			if (this->miscFiles->gizaPartTextures[k] != NULL) {
				operator delete(this->miscFiles->gizaPartTextures[k]);
			}
			if (this->miscFiles->gizaModels[k] != NULL) {
				delete this->miscFiles->gizaModels[k];
			}
		}
		for (k = 0; k < 1; k++) {
			if (this->miscFiles->shadowPartTextures[k] != NULL) {
				operator delete(this->miscFiles->shadowPartTextures[k]);
			}
			if (this->miscFiles->shadowModels[k] != NULL) {
				delete this->miscFiles->shadowModels[k];
			}
		}
		if (this->miscFiles->fileBuf != NULL) {
			VirtualFree(this->miscFiles->fileBuf, 0, MEM_RELEASE);
		}
		operator delete(this->miscFiles);
		this->miscFiles = NULL;
	}
}

// The steps of readMissionBin, in nextMissionBinReadSwitch, and of readMissionDat, in missionDatState
enum eREADMISSIONPROGRESS {
	eREADMISSIONPROGRESS_READ,
	eREADMISSIONPROGRESS_PARSE,
	eREADMISSIONPROGRESS_ADDTOLINKEDLIST,
	eREADMISSIONPROGRESS_DONE
};

// Address: 0x00030490
// Status: matching
BOOL FileManager::initMissionBin(UINT id) {
	LoadedMissionBin * mission = this->missionBins;
	while (mission != NULL) {
		if (mission->id == id) {
			return FALSE;
		}
		mission = mission->next;
	}
	this->nextMissionBinReadSwitch = eREADMISSIONPROGRESS_READ;
	this->missionId = id;
	mission = new LoadedMissionBin;
	this->pendingMissionBin = mission;
	memset(mission, 0, sizeof(LoadedMissionBin));
	return TRUE;
}

// Address: 0x000304F0
// Status: matching
// Reads the mission file D:\Media\Mission\mssnCCNN.bin (chapter and mission
// number as four digits), relocates it and appends it to the list.
BOOL FileManager::readMissionBin() {
	BOOL readOk;
	char missionBinPath[260];
	switch (this->nextMissionBinReadSwitch) {
	case eREADMISSIONPROGRESS_READ:
		wsprintf(missionBinPath, "D:\\Media\\Mission\\mssn%1d%1d%1d%1d.bin", ((this->missionId >> 16) / 10) % 10, (this->missionId >> 16) % 10, ((this->missionId & 0xFFFF) / 10) % 10, (this->missionId & 0xFFFF) % 10);
		readOk = this->BeginReadFromPath(missionBinPath, (void **)&this->pendingMissionBin->buf);
		if (!readOk) {
			return FALSE;
		}
		this->nextMissionBinReadSwitch = eREADMISSIONPROGRESS_PARSE;
	case eREADMISSIONPROGRESS_PARSE:
		readOk = this->FinishRead();
		if (!readOk) {
			return FALSE;
		}
		resolveMissionBinPtrs(this->pendingMissionBin->buf);
		this->nextMissionBinReadSwitch = eREADMISSIONPROGRESS_ADDTOLINKEDLIST;
	case eREADMISSIONPROGRESS_ADDTOLINKEDLIST:
		this->pendingMissionBin->ptrToNextOfPrev = this->ptrToNextOfLastMissionBin;
		*this->ptrToNextOfLastMissionBin = this->pendingMissionBin;
		this->ptrToNextOfLastMissionBin = &this->pendingMissionBin->next;
		this->pendingMissionBin->id = this->missionId;
		this->pendingMissionBin = NULL;
		this->nextMissionBinReadSwitch = eREADMISSIONPROGRESS_DONE;
	case eREADMISSIONPROGRESS_DONE:
		return TRUE;
	default:
		return FALSE;
	}
}

// Address: 0x00030630
// Status: matching
BOOL FileManager::checkMissionBin(UINT missionId) {
	for (LoadedMissionBin * mission = this->missionBins; mission != NULL; mission = mission->next) {
		if (mission->id == missionId) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00030660
// Status: matching
MissionBin * FileManager::getMissionBin(UINT id, int y, int z) {
	for (LoadedMissionBin * mission = this->missionBins; mission != NULL; mission = mission->next) {
		if (mission->id == id && y == 0) {
			return mission->buf;
		}
	}
	return NULL;
}

// Address: 0x00030690
// Status: matching
BOOL FileManager::initMissionDat(UINT id) {
	for (LoadedMissionDat * dat = this->missionDats; dat != NULL; dat = dat->next) {
		if (dat->id == id) {
			return FALSE;
		}
	}
	this->missionDatState = eREADMISSIONPROGRESS_READ;
	this->missionDatId = id;
	this->missionDatFile = NULL;
	this->missionDatReading = new LoadedMissionDat;
	memset(this->missionDatReading, 0, sizeof(LoadedMissionDat));
	MissionBin * bin = (MissionBin *)FileGet(eFILETYPE_MISSIONBIN, id, 0, 0);
	if (bin != NULL) {
		this->missionDatReading->count = bin->totalTags;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00030720
// Status: matching
BOOL FileManager::checkMissionDat(UINT id) {
	for (LoadedMissionDat * dat = this->missionDats; dat != NULL; dat = dat->next) {
		if (dat->id == id) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00030750
// Status: matching
void * FileManager::getMissionDat(UINT id, UINT y, UINT z) {
	for (LoadedMissionDat * dat = this->missionDats; dat != NULL; dat = dat->next) {
		if (dat->id == id) {
			switch (y) {
			case 0:
				return dat->recordHeads[z];
			case 1:
				return dat->drawRecords[z];
			}
		}
	}
	return NULL;
}

// Address: 0x000307A0
// Status: matching
void FileManager::freeMissionBin(UINT fileId) {
	if (this->pendingMissionBin != NULL) {
		if (this->pendingMissionBin->buf != NULL) {
			VirtualFree(this->pendingMissionBin->buf, 0, MEM_RELEASE);
		}
		delete this->pendingMissionBin;
		this->pendingMissionBin = NULL;
	}
	LoadedMissionBin * mission;
	for (mission = this->missionBins; mission != NULL; mission = mission->next) {
		if (mission->id == fileId) break;
	}
	if (mission != NULL) {
		if (mission->buf != NULL) {
			VirtualFree(mission->buf, 0, MEM_RELEASE);
		}
		*mission->ptrToNextOfPrev = mission->next;
		if (mission->next != NULL) {
			mission->next->ptrToNextOfPrev = mission->ptrToNextOfPrev;
		} else {
			this->ptrToNextOfLastMissionBin = mission->ptrToNextOfPrev;
		}
		delete mission;
	}
}

// Address: 0x00030850
// Status: matching
// Reads the mission data file D:\Media\Mission\mssnCCNN.dat: one record per
// tag of the mission, copied (0x50 bytes) into recordHeads and with a drawing record
// built from the mesh behind it in drawRecords.
BOOL FileManager::readMissionDat() {
	BOOL readOk;
	char path[260];
	switch (this->missionDatState) {
	case eREADMISSIONPROGRESS_READ:
		wsprintf(path, "D:\\Media\\Mission\\mssn%1d%1d%1d%1d.dat", ((this->missionDatId >> 16) / 10) % 10, (this->missionDatId >> 16) % 10, ((this->missionDatId & 0xFFFF) / 10) % 10, (this->missionDatId & 0xFFFF) % 10);
		readOk = this->BeginReadFromPath(path, (void **)&this->missionDatFile);
		if (!readOk) {
			return FALSE;
		}
		this->missionDatState = eREADMISSIONPROGRESS_PARSE;
	case eREADMISSIONPROGRESS_PARSE:
		readOk = this->FinishRead();
		if (!readOk) {
			return FALSE;
		}
		this->missionDatReading->recordHeads = new MissionDatRecordHead *[this->missionDatReading->count];
		memset(this->missionDatReading->recordHeads, 0, this->missionDatReading->count * 4);
		this->missionDatReading->drawRecords = new BatchDrawRecord *[this->missionDatReading->count];
		memset(this->missionDatReading->drawRecords, 0, this->missionDatReading->count * 4);
		{
			MissionDatRecord * file = this->missionDatFile;
			MissionDatRecord * next = file;
			HRESULT hr = g_batchBuffer.AllocBuffers();
			if (hr >= 0) {
				MissionDatRecord * record;
				do {
					record = next;
					if (record->index >= 0 && record->index < (int)this->missionDatReading->count) {
						this->missionDatReading->recordHeads[record->index] = new MissionDatRecordHead;
						*this->missionDatReading->recordHeads[record->index] = *record;
						FileSection * mesh = &record->mesh;
						RelocateModel(mesh, (ModelNode *)&mesh->first);
						this->missionDatReading->drawRecords[record->index] = new BatchDrawRecord;
						AppendBatchMesh(this->missionDatReading->drawRecords[record->index], record->index, g_pMGameGLInterface, g_drawFactory, (MeshDescription **)&mesh->first);
					}
					next = (MissionDatRecord *)((BYTE *)next + record->size);
				} while (record->index >= 0);
				g_batchBuffer.CreateMeshHandle();
			}
		}
		VirtualFree(this->missionDatFile, 0, MEM_RELEASE);
		this->missionDatFile = NULL;
		this->missionDatState = eREADMISSIONPROGRESS_ADDTOLINKEDLIST;
	case eREADMISSIONPROGRESS_ADDTOLINKEDLIST:
		this->missionDatReading->ptrToNextOfPrev = this->missionDatsTail;
		*this->missionDatsTail = this->missionDatReading;
		this->missionDatsTail = &this->missionDatReading->next;
		this->missionDatReading->id = this->missionId;
		this->missionDatReading = NULL;
		this->missionDatState = eREADMISSIONPROGRESS_DONE;
	case eREADMISSIONPROGRESS_DONE:
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00030B30
// Status: matching
// Frees the mission data being read, then the one of the id.
void FileManager::freeMissionDat(UINT id) {
	g_batchBuffer.ReleaseMesh();
	if (this->missionDatReading != NULL) {
		if (this->missionDatReading->recordHeads != NULL) {
			for (UINT k = 0; k < this->missionDatReading->count; k++) {
				if (this->missionDatReading->recordHeads[k] != NULL) {
					delete this->missionDatReading->recordHeads[k];
				}
			}
			delete[] this->missionDatReading->recordHeads;
		}
		if (this->missionDatReading->drawRecords != NULL) {
			for (UINT k = 0; k < this->missionDatReading->count; k++) {
				if (this->missionDatReading->drawRecords[k] != NULL) {
					delete this->missionDatReading->drawRecords[k];
				}
			}
			delete[] this->missionDatReading->drawRecords;
		}
		if (this->missionDatFile != NULL) {
			VirtualFree(this->missionDatFile, 0, MEM_RELEASE);
			this->missionDatFile = NULL;
		}
		delete this->missionDatReading;
		this->missionDatReading = NULL;
	}
	LoadedMissionDat * dat;
	for (dat = this->missionDats; dat != NULL; dat = dat->next) {
		if (dat->id == id) break;
	}
	if (dat != NULL) {
		if (dat->recordHeads != NULL) {
			for (UINT k = 0; k < dat->count; k++) {
				if (dat->recordHeads[k] != NULL) {
					delete dat->recordHeads[k];
				}
			}
			delete[] dat->recordHeads;
		}
		if (dat->drawRecords != NULL) {
			for (UINT k = 0; k < dat->count; k++) {
				if (dat->drawRecords[k] != NULL) {
					delete dat->drawRecords[k];
				}
			}
			delete[] dat->drawRecords;
		}
		*dat->ptrToNextOfPrev = dat->next;
		if (dat->next != NULL) {
			dat->next->ptrToNextOfPrev = dat->ptrToNextOfPrev;
		} else {
			this->missionDatsTail = dat->ptrToNextOfPrev;
		}
		delete dat;
	}
}
