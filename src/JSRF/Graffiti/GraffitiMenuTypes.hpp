/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenuTypes.hpp
What the files of the tag editor need: its quads, tables and texts.
*/

#ifndef GRAFFITIMENUTYPES_HPP
#define GRAFFITIMENUTYPES_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Menu/CharacterGridMenu.hpp"   // CTrtSoundXbox, drawTextNow
#include "../Effect/CLensFlare.hpp"   // CModel, LightStack
#include "../Mission/RacePathManager.hpp"   // g_lighting, g_alphaBlendEnabled, g_texIndexPerStage, rint
#include "../Core/CBatchBuffer.hpp"   // g_textureOps
#include "GraffitiCamera.hpp"   // CGraffitiCamera (the camera of the menu scene)
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/MGameGL.hpp"   // TextureDesc
#include <xtl.h>
#include "../Event/CFadeManager.hpp"
#include "Graffiti.hpp"   // the surfaces, quads and tags of the graffiti code
#include "../Hud/Timer.hpp"

void SetFadeEndColour(DWORD packed, float fSpeed);
float TextStringWidth(float scale, char * text);

UINT Random();

// The quads of the editor; g_pictureBackgroundQuads by tag size
extern CQuadBatch * g_pictureBackgroundQuads[5];
extern CQuadBatch * g_editorPictureQuads;
extern CQuadBatch * g_unusedQuads;
extern CQuadBatch * g_brushCursorQuads;
extern CQuadBatch * g_canvasBackgroundQuads;

// The texts by language
extern char ** graffitiMenuStrings[6];
extern char ** g_okHintTexts[6];
extern char ** g_backHintTexts[6];
extern char ** g_saveHintTexts[];
extern char ** g_entryHintTexts[6];
extern char ** g_eraseWarningTexts[6];
extern char ** g_screenDescriptions[];    // then by eGRAFFITISCREEN
// By language, then by port
extern char ** reconnectController[6];
extern UINT g_activeController;

extern char * g_digitStrings[10];
extern char * g_tagSizeNames[];
extern char * g_bigDigitStrings[10];

// By the entry of the list of tools
extern int g_mainEntryScreens[];
// Where the scene of a picture stands
struct ScenePosition {
	float x;
	float y;
	float depth;
};
extern ScenePosition g_scenePositions[]; // by zoom * 5 + tag size
extern float g_partsSceneDepths[];     // by tag size
extern int g_wallByTagSize[];        // by tag size, the index in CGraffitiMenu::wallShown
extern float g_keyboardPage0Transform[];      // the texture transforms of the three pages of the keyboard
extern float g_keyboardPage1Transform[];
extern float g_keyboardPage2Transform[];
extern BYTE g_screenHasText[];       // by eGRAFFITISCREEN, the tool has a hint

extern UINT  g_pulseAlpha;   // 0x60 to 0xFF

// The wall under the cursor: the rate of its tint, and how long it still pops out, from 0.5 on
extern float g_wallTintRate;
extern float g_wallPopTime;
// The tint of the highlighted wall, 0 to 1
extern float g_wallTint;

extern BYTE g_pickerCursorMask[];   // 10 by 10: the shape of the picker cursor
extern BYTE g_pickerFrameMask[];   // 20 by 20: the frame of the picker
extern BYTE g_pickerColours[];   // three bytes each: red, green, blue
// The bitmaps of the brush, 24 by 24 bytes for each size: the outline, and the shape (the
// colour picker shows it too)
extern BYTE g_brushOutlines[][24];
extern BYTE g_brushShapes[][24];

extern BYTE g_cameraFollowsBrush[][5];   // by zoom and tag size, the view follows the brush
struct PictureScale { float x; float y; };
extern PictureScale g_pictureScales[5];
extern float g_stampTexTransform[7];    // of the stamp shown
#define g_stampU g_stampTexTransform[2]
#define g_stampV g_stampTexTransform[5]
struct StampOffset { float u; float v; };
extern StampOffset g_stampOffsets[];

// Where the picture of a tag is drawn and which part of its texture it covers, by zoom * 5 + tag size
struct PictureFrame {
	float left;        // 0x00
	float top;         // 0x04
	UINT  pitch;       // 0x08, pixels in a row of the texture
	float u0;          // 0x0C
	float v0;          // 0x10
	float u1;          // 0x14
	float v1;          // 0x18
	float unused_0x1C;
	float unused_0x20;
	float width;       // 0x24, also the right edge
	float height;      // 0x28, also the bottom edge
};
extern PictureFrame g_pictureFrames[15];

// By tag size
struct CanvasBackgroundUV {
	float u0;
	float v0;
	float u1;
	float v1;
};
extern CanvasBackgroundUV g_canvasBackgroundUVs[];
// The four corners, by tag size
struct PictureBackgroundUV {
	float c[8];
};
extern PictureBackgroundUV g_pictureBackgroundUVs[];
extern GraffitiPos g_picturePositions[5];
extern GraffitiVertex g_pictureBackgroundVertices[5][4]; // drawn through g_pictureBackgroundQuads

// By brush size and by zoom: the reach of the brush, its scale and its least offset
extern float g_brushReach[5];
extern float g_zoomScales[3];
extern float g_brushMinOffset[5];
// By brush size: how far the grains spread, the pause between two and their speed
extern UINT  g_grainScatterMasks[5];
extern UINT  g_grainDelays[5];
extern float g_grainSpeeds[5];
extern float g_grainScatterEven[16];
extern float g_grainScatterOdd[16];
// The bitmap of the stamp cursor (32 by 32 bytes), and the sizes of the cursor by brush size and by zoom
extern BYTE g_stampCursorShape[32][32];
extern float g_cursorReach[5];
extern float g_cursorZoomScales[3];
extern float g_cursorMinOffset[5];
extern float g_stampCursorReach;
extern float g_stampCursorMinOffset;
// The bits of a stamp (32 by 32), by stamp: one dword a row, the high bit is the left pixel
extern UINT g_stampBitmaps[64][32];
// The stamp shown, one dword a pixel (0 or 1)
extern UINT g_stampPixels[32 * 32];

// The sizes of the pictures of a tag, by tag size
extern UINT g_pictureCounts[5];   // pixels
extern UINT g_thumbnailCounts[5];
extern UINT g_compressedDwords[5];
struct TagExtent {
	UINT columns;   // tiles in the texture of the menu
	UINT rows;
	UINT pitch;
};
extern TagExtent g_pictureExtents[5];
extern UINT g_picturePixels[5];   // of the copy in 32 bits
extern UINT g_pictureBytes[5];   // the same in bytes
struct TagTiles {
	UINT columns;   // of 128 by 128 pixels
	UINT rows;
};
extern TagTiles g_tileGrids[5];
extern UINT g_pictureWidths[5];
extern UINT g_bufferSizes[5][4]; // of the four buffers of a save
extern char * tagSaveImagePaths[5];
extern char * g_saveImageName;   // of the image that is copied beside the save

// The buffers of a tag: the pixels, the thumbnail and the picture in 16 bits (565, 0xC618 is clear), and the
// buffers of a save of it
extern DWORD * g_savedPixels;
extern WORD * g_savedThumbnail;  // every 4th or 8th pixel
extern WORD * g_savedPicture;
extern WORD   g_thumbnail[];
extern BYTE   g_tagHeader[16];   // of the save: the size, then 'JSRF'
extern WCHAR  g_saveGameName[];     // GRAFFITInnn
extern WORD * g_picture16;
extern DWORD * g_picture32;
extern WORD * g_tagBufferSS;   // the picture of the tag, by size
extern WORD * g_tagBufferS;
extern WORD * g_tagBufferM;
extern WORD * g_tagBufferL;
extern WORD * g_tagBufferXL;

#include "CGraffitiMenu.hpp"

#include "CGraffitiPicker.hpp"

#include "CGraffitiCreator.hpp"

void SaveThread();
DWORD __stdcall ScanThread(void * unused);

#endif
