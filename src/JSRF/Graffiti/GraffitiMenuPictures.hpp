/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenuPictures.hpp
Declarations for the object at 0x00120420 (see GraffitiMenuPictures.cpp): members of CGraffitiMenu (the
object with the id eACTID_GRAFFITIMENU) and the small action
CGraffitiTagBoard (vtable 0x001D9118, its constructor and destructor) that prepares them.
*/

#ifndef GRAFFITIMENUPICTURES_HPP
#define GRAFFITIMENUPICTURES_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Mission/RacePathManager.hpp" // g_lighting, g_alphaBlendEnabled, g_texIndexPerStage, rint (CModel)
#include "../Core/CBatchBuffer.hpp" // g_textureOps
#include "../../MUSASHI/MMatrix.hpp"
#include "Graffiti.hpp"   // the surfaces, quads and tags of the graffiti code

// The vertex buffers of the quads (Graffiti.hpp)
extern CQuadBatch * g_previewQuads[5];
extern CQuadBatch * g_unusedQuad;
extern CQuadBatch * g_tagQuad;
extern DWORD * g_savedPixels;   // a copy of the pixels of canvasSurface, 0x100000 bytes
extern WORD * g_savedThumbnail;  // 0x2000 bytes
extern WORD * g_savedPicture;    // 0x80000 bytes
extern UINT g_picturePixelCounts[];    // the pixels (dwords) of the picture by tag size

struct GraffitiSize { int w; int h; };
struct GraffitiPlace { float x; float y; float scale; };
struct GraffitiPixels { UINT pitch; UINT cols; UINT rows; UINT step; };
extern GraffitiVertex g_previewVertices[8]; // the quad of the preview, drawn through g_previewQuads
extern GraffitiVertex g_tagQuadVertices[4];    // the quad of the tag, drawn through g_tagQuad
extern GraffitiSize  g_tagPictureSizes[];     // by tag size: size of the picture
extern GraffitiPos   g_picturePositions[];     // position
extern GraffitiPlace g_previewPlaces[];
extern float g_tagQuadWidths[];
extern float g_tagQuadHeights[];
extern float g_tagQuadTexWidths[];
extern float g_tagQuadTexHeights[];
extern GraffitiSize  g_renderSizes[];
extern GraffitiPixels g_pictureSampling[];
extern GraffitiSize  g_filePictureSizes[];

#include "CGraffitiMenu.hpp"

// The page that picks the graffiti to use (vtable 0x001DA2C0, GraffitiTagEdit.hpp), the object eACTID 0x1DE3
#include "CGraffitiPicker.hpp"

void SetFadeEndColour(DWORD packed, float fSpeed);
int  IsFadeOver();
void drawTextNow(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
// Per language: two strings of the small action CGraffitiTagBoard
extern char ** g_tagBoardHints[];
// Per language: the strings of the tag board
extern char ** g_backHintTexts[];

#include "CGraffitiTagBoard.hpp"

#endif
