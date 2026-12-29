/* JSRF Decompilation: JSRF/Graffiti/CGraffitiMenu.hpp
CGraffitiMenu, the graffiti menu: the walls to pick a page from, the board of tags, and the editor of a tag
with its brushes, its 15 letters, its keyboard and its saves. Its members are defined in ColourPicker.cpp and
the GraffitiMenu*.cpp, GraffitiTag*.cpp and GraffitiListModels.cpp files.
*/

#ifndef CGRAFFITIMENU_HPP
#define CGRAFFITIMENU_HPP

#include "../Event/Action.hpp"
#include "Graffiti.hpp"   // the surfaces, quads and tags of the graffiti code

struct CModel;
struct CameraBlock;
struct CameraAnim;

// A grain of the spray; a free one is not active
struct GraffitiGrain {
	BYTE  active;      // 0x00
	BYTE  red;         // 0x01
	BYTE  green;       // 0x02
	BYTE  blue;        // 0x03
	BYTE  alpha;       // 0x04
	BYTE  count;       // 0x05, 1 to 3: how many pixels it paints
	BYTE  pad_0x06[2];
	float fall;        // 0x08, how far it has dropped
	float x;           // 0x0C
	float y;           // 0x10
	float speed;       // 0x14
	WORD  wait;        // 0x18, frames until it runs
	WORD  life;        // 0x1A
};

// CGraffitiMenu::mode
enum eGRAFFITIMODE {
	eGRAFFITIMODE_NONE,
	eGRAFFITIMODE_BRUSH   = 2,
	eGRAFFITIMODE_LETTERS,
	eGRAFFITIMODE_SAVE
};

// CGraffitiMenu::screen
enum eGRAFFITISCREEN {
	eGRAFFITISCREEN_SPRAY,
	eGRAFFITISCREEN_STAMP,
	eGRAFFITISCREEN_ERASER,
	eGRAFFITISCREEN_ZOOM,
	eGRAFFITISCREEN_ERASEALL,
	eGRAFFITISCREEN_LETTERS,     // the tools of the letters
	eGRAFFITISCREEN_SAVE,
	eGRAFFITISCREEN_LEAVE,
	eGRAFFITISCREEN_KEYBOARD,
	eGRAFFITISCREEN_FONT,
	eGRAFFITISCREEN_MOVE,
	eGRAFFITISCREEN_SCALE,
	eGRAFFITISCREEN_TURN,
	eGRAFFITISCREEN_PERSPECTIVE,
	eGRAFFITISCREEN_DESIGN,
	eGRAFFITISCREEN_CLEAR,
	eGRAFFITISCREEN_BRUSH,       // back to the tools of the brush
	eGRAFFITISCREEN_LIST         // the tools to pick from
};

// CGraffitiMenu::phase
enum eGRAFFITIPHASE {
	eGRAFFITIPHASE_INPUT,
	eGRAFFITIPHASE_FADEOUT,
	eGRAFFITIPHASE_LEAVE,
	eGRAFFITIPHASE_CAMERA   = 4,
	eGRAFFITIPHASE_FADEIN,       // of the texts
	eGRAFFITIPHASE_DISKFULL
};

// CGraffitiMenu::boardState
enum eGRAFFITIBOARD {
	eGRAFFITIBOARD_START       = -1,
	eGRAFFITIBOARD_PICK,
	eGRAFFITIBOARD_ASK,
	eGRAFFITIBOARD_LEAVE,
	eGRAFFITIBOARD_SCAN,
	eGRAFFITIBOARD_LOAD        = 5,
	eGRAFFITIBOARD_SAVE,
	eGRAFFITIBOARD_NOTREAD,
	eGRAFFITIBOARD_NOTWRITTEN,
	eGRAFFITIBOARD_DISKFULL,
	eGRAFFITIBOARD_SHOWTAG,
	eGRAFFITIBOARD_HIDETAG,
	eGRAFFITIBOARD_WAITFORSCAN = 13
};

// CGraffitiMenu::keyboardPhase
enum eGRAFFITIKEYBOARD {
	eGRAFFITIKEYBOARD_FADEIN,
	eGRAFFITIKEYBOARD_INPUT,
	eGRAFFITIKEYBOARD_FADEOUT
};

// CGraffitiMenu::zoomAnimation
enum eGRAFFITIZOOM {
	eGRAFFITIZOOM_REST,
	eGRAFFITIZOOM_IN,
	eGRAFFITIZOOM_OUT
};

// What ShowSaveMessage shows
enum eGRAFFITIMESSAGE {
	eGRAFFITIMESSAGE_NOTWRITTEN, // the English one says that the graffiti is being saved
	eGRAFFITIMESSAGE_NOTREAD,
	eGRAFFITIMESSAGE_SAVES,
	eGRAFFITIMESSAGE_LOADS,
	eGRAFFITIMESSAGE_DISKFULL
};

// CGraffitiMenu::cursorMode
enum eGRAFFITICURSOR {
	eGRAFFITICURSOR_NONE,
	eGRAFFITICURSOR_BRUSH,
	eGRAFFITICURSOR_ERASER,
	eGRAFFITICURSOR_STAMP
};

// CGraffitiMenu::tagType of a tag made with this menu, behind the sizes of the tags of the game
enum eGRAFFITITAGTYPE {
	eGRAFFITITAGTYPE_CUSTOM = 5
};

// CGraffitiMenu::driveSlot, behind the eight memory units
enum eGRAFFITIDRIVE {
	eGRAFFITIDRIVE_HARDDISK = 8
};

// CGraffitiMenu::keyboardPage, and the kind of a glyph
enum eKEYBOARDPAGE {
	eKEYBOARDPAGE_LETTERS, // and digits
	eKEYBOARDPAGE_KANA,
	eKEYBOARDPAGE_PICTURES
};

struct CGraffitiMenu : CActBase {
	// The entries of a box that asks
	enum {
		ANSWER_YES,
		ANSWER_NO
	};

	// The pages to pick from (cursor): CGraffitiPicker, CGraffitiCreator, CGraffitiTagBoard
	enum {
		PAGE_PICKER,
		PAGE_CREATOR,
		PAGE_BOARD
	};

	// selectedPart, when it is no single part
	enum {
		PART_ALL_LETTERS = -2,
		PART_ALL_KANA
	};

	enum {
		STATE_START,
		STATE_WAIT_FOR_SEQUENCE,
		STATE_WAIT_FOR_SCAN,
		STATE_SHOW_PAGES,
		STATE_PICK_PAGE,
		STATE_PAGE_OPEN,
		STATE_OPEN_EDITOR,       // on the tag that the board gave
		STATE_EDITOR_OPEN,
		STATE_OPEN_PAGE
	};

	eACTID                childId;                  // 0x44, the open page: eACTID_GRAFFITIPICKER, CREATOR or TAGBOARD
	UINT                  counter;                  // 0x48, frames in the state
	DWORD                 framesSinceDraw;          // 0x4C, the stamp waits for 5, a line for 1
	UINT                  pressure;                 // 0x50, how thick the paint is, up to 0xFE
	float                 lineX;                    // 0x54, where the line being drawn is
	float                 lineY;                    // 0x58
	GraffitiVertex    canvasVertices[4];        // 0x5C
	BYTE                  pad_0xBC[0xEC - 0xBC];
	GraffitiVertex    canvasBackgroundVertices[4]; // 0xEC
	GraffitiVertex    brushCursorVertices[4];   // 0x14C
	DWORD                 saveDevice;               // 0x1AC
	DWORD                 saveCount;                // 0x1B0
	char                  driveLetter;              // 0x1B4
	BYTE                  pad_0x1B5[0x1C0 - 0x1B5];
	int                   state;                    // 0x1C0, STATE_*
	WORD                  cursor;                   // 0x1C4, PAGE_, the page picked on the menu
	BYTE                  pad_0x1C6[0x1C8 - 0x1C6];
	int                   mode;                     // 0x1C8, eGRAFFITIMODE
	int                   screen;                // 0x1CC, eGRAFFITISCREEN
	int                   zoomAnimation;                // 0x1D0, eGRAFFITIZOOM
	int                   phase;                // 0x1D4, eGRAFFITIPHASE
	float                 tagFade;                // 0x1D8
	UINT                  tagSize;                  // 0x1DC, 0 to 4, SS to XL
	UINT                  padState;                 // 0x1E0, 1 while the active controller is missing
	UINT                  driveSlot;                // 0x1E4
	int                   slotScanned[9];             // 0x1E8
	int                   keyboardPhase;                // 0x20C, eGRAFFITIKEYBOARD
	UINT                  saveNumber;               // 0x210, the number in the name of the save (GRAFFITI001)
	int                   boardState;                // 0x214, eGRAFFITIBOARD
	int                   fromHardDisk;                // 0x218, 0: the chosen tag is on a memory unit
	int                   cellIndex;                // 0x21C, the chosen cell of the board
	int                   tagFromHardDisk;          // 0x220, the same of the tag in use
	int                   tagIndex;                // 0x224
	int                   stickX;                   // 0x228, -1, 0 or 1, for one frame of a push and again while it is held
	int                   stickXHeld;               // 0x22C
	int                   stickY;                   // 0x230
	int                   stickYHeld;               // 0x234
	BYTE                  pad_0x238[0x438 - 0x238];
	ULARGE_INTEGER        freeBytesAvailable;       // 0x438
	ULARGE_INTEGER        totalBytes;               // 0x440
	ULARGE_INTEGER        totalFreeBytes;           // 0x448
	DWORD                 cursorPulse2;             // 0x450
	BYTE                  cursorPulse2Falling;// 0x454
	BYTE                  pad_0x455[0x458 - 0x455];
	float                 okIconX;                      // 0x458
	float                 okIconY;                      // 0x45C
	float                 okIconZ;                      // 0x460
	float                 backIconX;                     // 0x464, the icon of the hint of B
	float                 backIconY;                     // 0x468
	float                 backIconZ;                     // 0x46C
	UINT                  cursorPulse;                // 0x470
	BYTE                  cursorPulseFalling;                // 0x474
	BYTE                  pad_0x475[0x478 - 0x475];
	float                 sceneX;                   // 0x478, from g_scenePositions
	float                 sceneY;                   // 0x47C
	float                 sceneDepth;               // 0x480
	BYTE                  pad_0x484[0x48C - 0x484];
	float                 listDepth;                // 0x48C
	float                 partsX;                // 0x490, where the parts are drawn
	float                 partsY;                // 0x494
	float                 partsZ;                // 0x498
	UINT                  textures1[80];            // 0x49C, texture keys, from the entry 0x77 of the file on
	UINT                  textures2[80];            // 0x5DC, from the entry 0x27 on
	UINT                  textures3[14];            // 0x71C
	UINT                  backgroundTextures[4];    // 0x754, the entries 0x1A, 0x0D, 0x25 and 0x01
	UINT                  textures5[80];            // 0x764, the other entries
	UINT                  canvasKey;                // 0x8A4, texture keys
	UINT                  renderKey;                // 0x8A8
	UINT                  brushKey;                 // 0x8AC
	UINT                  pickerKey;                // 0x8B0, the colour picker, also the frame of a page
	BYTE                  pad_0x8B4[0x904 - 0x8B4];
	UINT                  tagKey;                       // 0x904
	UINT                  pictureKey;                      // 0x908
	WORD                  hasPicture;                // 0x90C
	BYTE                  slotGood[280];            // 0x90E, 28 a page (column + row * 7): a good save is there
	BYTE                  slotTagSize[280];         // 0xA26, its size
	BYTE                  pad_0xB3E[0xB40 - 0xB3E];
	int                   page;                     // 0xB40, of the board, 0 to 9
	int                   tagType;                  // 0xB44, 0 to 4 a tag of the game by its size, else eGRAFFITITAGTYPE
	int                   column;                   // 0xB48, -1 and 7 off the board
	int                   row;                      // 0xB4C
	CSurfaceBase * canvasSurface;            // 0xB50, the picture being drawn
	CSurfaceBase * renderSurface;            // 0xB54
	CSurfaceBase * brushSurface;             // 0xB58
	BYTE *                pixels;                   // 0xB5C, of the surface that is locked
	CSurfaceBase * tagSurface;               // 0xB60
	CSurfaceBase * pictureSurface;           // 0xB64
	UINT                  colourR;                  // 0xB68
	UINT                  colourG;                  // 0xB6C
	UINT                  colourB;                  // 0xB70
	UINT                  zoom;                     // 0xB74, 0 to 2: the picture is drawn at 1, 1/2 or 1/4
	UINT                  strength;                 // 0xB78
	UINT                  sprayDelay;               // 0xB7C
	UINT                  still;                    // 0xB80
	float                 brushX;                   // 0xB84, where the line goes to
	float                 brushY;                   // 0xB88
	float                 lastBrushX;               // 0xB8C, where the line comes from
	float                 lastBrushY;               // 0xB90
	float                 scrollX;                  // 0xB94
	float                 scrollY;                  // 0xB98
	float                 pickerColumn;             // 0xB9C, the cursor of the colour picker, 0 to 15
	float                 pickerRow;                // 0xBA0, 0 to 7
	UINT                  pickerBlink;                // 0xBA4
	UINT                  holdUp;                   // 0xBA8, frames that the direction is held
	UINT                  holdDown;                 // 0xBAC
	UINT                  holdLeft;                 // 0xBB0
	UINT                  holdRight;                // 0xBB4
	DWORD                 inputEnabled;             // 0xBB8
	DWORD                 hasPainted;               // 0xBBC
	int                   brushSize;                // 0xBC0
	int                   stamp;                    // 0xBC4
	float                 scroll;                   // 0xBC8
	int                   cursorMode;                // 0xBCC, eGRAFFITICURSOR
	float                 cursorX;                  // 0xBD0
	float                 cursorY;                  // 0xBD4
	BYTE                  blinkR;                   // 0xBD8, the outline of the cursor of the colour picker
	BYTE                  blinkG;                   // 0xBD9
	BYTE                  blinkB;                   // 0xBDA
	BYTE                  unused_0xBDB;
	UINT                  blink;                    // 0xBDC
	GraffitiGrain     grains[16];               // 0xBE0
	BYTE                  pad_0xDA0[0xDA4 - 0xDA0];
	int                   selectedPart;                // 0xDA4, or PART_
	GraffitiPart      parts[15];                // 0xDA8
	GraffitiView       view;                    // 0x1078
	GraffitiView       layerViews[5];           // 0x1088
	int                   selectionModel;               // 0x10D8, a model to show, or -1
	DWORD                 unused_0x10DC;               // 0x10DC
	float                 layerX;               // 0x10E0
	float                 layerY;               // 0x10E4
	float                 layerZ;               // 0x10E8
	int                   keyboardPage;               // 0x10EC, eKEYBOARDPAGE, also the kind of keyGlyph
	int                   keyboardColumn;               // 0x10F0, its cursor, 0 to 17
	int                   keyboardRow;               // 0x10F4, 0 to 3
	UINT                  keyboardHoldUp;               // 0x10F8, frames that the direction is held
	UINT                  keyboardHoldDown;               // 0x10FC
	UINT                  keyboardHoldLeft;               // 0x1100
	UINT                  keyboardHoldRight;               // 0x1104
	int                   keyboardPart;               // 0x1108, the part that the keyboard writes
	DWORD                 keyboardState;            // 0x110C
	DWORD                 unused_0x1110;               // 0x1110
	int                   keyGlyph;               // 0x1114, a glyph, or -1
	BYTE                  showKeyGlyph;               // 0x1118, keyGlyph is drawn over the selection, once
	BYTE                  unused_0x1119;               // 0x1119
	WORD                  firstKindFont;                 // 0x111A, the font of the letters
	WORD                  secondKindFont;                 // 0x111C, the font of the kana
	WORD                  defaultTextureIndex;               // 0x111E
	UINT                  repeatYUp;                // 0x1120
	UINT                  repeatYDown;              // 0x1124
	UINT                  repeatXLeft;              // 0x1128
	UINT                  repeatXRight;             // 0x112C
	int                   leaveBoxEntry;            // 0x1130, ANSWER_
	int                   eraseAllBoxEntry;            // 0x1134, ANSWER_
	int                   pageBoxEntry;               // 0x1138, ANSWER_
	DWORD                 unused_0x113C;            // 0x113C
	UINT *                font1Keys[370];           // 0x1140, font1.bin, the texture keys of the glyphs
	CModel *            font1Models[370];           // 0x1708, font1.dat, the glyphs
	CModel *            font1Models2[370];          // 0x1CD0, the glyphs again, drawn over the selected part
	UINT *                modelKeys[128];           // 0x2298, model.bin, the texture keys of the models
	CModel *            models[128];                // 0x2498, model.dat
	Motion *  motionDat[5];             // 0x2698
	UINT *                keyboardKeysA[70];        // 0x26AC, the texture keys of the keyboard
	UINT *                keyboardKeysB[70];        // 0x27C4, the same, highlighted
	CModel *            keyboard[70];               // 0x28DC
	UINT *                wallKeys[12];             // 0x29F4, wall.bin
	CModel *            wallModels[12];             // 0x2A24
	UINT *                listKeys[137];            // 0x2A54, List.bin
	CModel *            listModels[137];            // 0x2C78
	BYTE                  modelShown[128];          // 0x2E9C, drawn in this frame
	float                 frame[128];               // 0x2F1C, of the motion of each model
	BYTE                  motion[128];              // 0x311C, of each model, in motionDat
	BYTE                  keyboardShown[70];        // 0x319C
	BYTE                  wallShown[12];            // 0x31E2
	BYTE                  listShown[137];           // 0x31EE
	BYTE                  pad_0x3277[0x3278 - 0x3277];
	GraffitiPart      layers[5][15];            // 0x3278
	GraffitiTags      tags[4];                  // 0x4088
	DWORD                 savedSelected[4];            // 0x4128
	DWORD                 savedCustom[4];            // 0x4138
	CameraBlock *         cameraDat0;               // 0x4148, the path of the camera
	CameraAnim *          cameraDat1;               // 0x414C
	float                 cameraFrame;               // 0x4150, up to 299
	BYTE                  skipCamera;               // 0x4154
	BYTE                  pad_0x4155[0x4158 - 0x4155];
	float                 alpha;                    // 0x4158, of the text and the list models, 0 to 1
	float                 shiftX;                   // 0x415C
	float                 shiftY;                   // 0x4160
	DWORD                 offsetX;                  // 0x4164
	DWORD                 offsetY;                  // 0x4168
	float                 scale;                    // 0x416C
	DWORD                 fieldOfView;              // 0x4170, 0x3555, 75 degrees
	float                 posX;                     // 0x4174
	float                 posY;                     // 0x4178
	float                 posScale;                 // 0x417C

	CGraffitiMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGraffitiMenu();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void CreateTextures();
	void FreeTextures();
	void CreatePreviewQuads();
	void ReleasePreviewQuads();
	void SaveCanvas(int index);
	void CapturePicture(int index);
	void RestoreCanvas(int index);
	void RenderPictureUnlit(int index);
	void DrawPreviewQuadWithMenuAlpha(int index);
	void DrawPreviewQuadWithAlpha(int index, float alpha);
	void ResetLayer();
	void StepPartFont();
	void InputTurn();
	void ClearPart();
	void StepPerspective();
	void InputScale();
	void InputMove();
	void StepPartDesign();
	void SelectPart();
	void DrawGlyphs();
	void DrawLayer();
	void ShowKeyboard();
	int  InputKeyboard();
	void DrawHintIcon(BOOL back);

	void CreateColourPicker();
	void FreeColourPicker();
	void ClearColourPicker();
	void InputColourPicker();
	void DrawColourPickerCursor();
	void DrawColourPicker();
	int  InputSaveBox();
	int  InputYesNo();
	void MakeSaveName(DWORD fromHardDisk, int index);
	void AllocSaveBlocks();
	void FreeSaveBlocks();
	int  WriteTagSave(char drive, unsigned short * saveGameName, UINT tagSize, DWORD fromHardDisk, DWORD slot);
	int  ReadTagSaveOfSize(char drive, DWORD fromHardDisk, int slot);
	int  ReadTagSave(char drive, DWORD fromHardDisk, int slot);
	int  CheckTagSave(char drive, DWORD fromHardDisk, int slot);
	BOOL ReadFreeSpace(int slot);
	BOOL HasRoomFor(int tagSize, int replacedSize);
	BOOL CheckHardDiskSpace(int tagSize);
	int  CompressPicture(UINT size);
	int  SaveTag(DWORD fromHardDisk, DWORD slot);
	int  LoadTag(DWORD fromHardDisk, DWORD slot);
	int  LoadTagPicture(int fromHardDisk, int cell);
	int  LoadCustomTag(BOOL fromHardDisk, DWORD tag);
	int  ScanHardDisk(int slot);
	int  StartScan(UINT slot);
	void UnpackStamp();
	void StepStamp();
	void CreateEditor();
	void ClearEditor();
	void FreeEditor();
	void StepBrushSize();
	void MoveBrush();
	void StartGrain();
	void PaintGrain(int index);
	void PaintBrush();
	void EraseAll();
	void DrawBrushCursor();
	void DrawEditorPicture();
	void DrawCanvasBackground();
	void DrawPictureBackground(int index);
	void CreatePictureBackgroundQuads();
	void ReleasePictureBackgroundQuads();
	void StepGrains();
	void PaintLine();
	void PaintSpacedLine();
	void StepEditor();
	int  InputTagSizePage();
	void ResetBoardCursor();
	int  InputBoardCell();
	int  InputEraseAllBox();
	void HideYesNoModels();
	void DrawYesNoModels();
	void DrawCellNumber();
	void DrawCellDigits();
	void DrawNumber(UINT number, float x, float y);
	void MessageJapanese(UINT message);
	void MessageEnglish(UINT message);
	void MessageFrench(UINT message);
	void MessageGerman(UINT message);
	void MessageSpanish(UINT message);
	void MessageItalian(UINT message);
	void ShowSaveMessage(int message);
	int  InputLeaveBox(int unused);
	void showReconnectControllerMessage();

	void Nop0Arg();
	void PlayMenuSound(UINT soundId);   // eSYSSOUND
	void DrawSavedLayer(int index);
	void DrawPreviewQuad(int index, D3DCOLOR colour);
	void CopyFilePicture(int layer);
	void BackUpTagPixels(int backupIndex);
	void RestoreTagPixels(int backupIndex);
	void DrawTagQuad(int index, int customIndex, int unused);
	void DrawPlainTagQuad(int index);
	void RenderPicture(int layer);
	void ResetPart(int part);
	void ResetSavedLayers();
	void SaveLayer(int layer);
	void RestoreLayer(int layer);
	int  GlyphModel();
	void DrawPart(struct GraffitiPart * part, struct GraffitiView * view);
	void SetGlyph(int part, int id);
	void SetVoicingMark(int voicingMark);
	void ResetEditing();
	void ReadStick();
	int  GetStickX();
	int  GetStickY();
	void WatchControllers();
};

#endif
