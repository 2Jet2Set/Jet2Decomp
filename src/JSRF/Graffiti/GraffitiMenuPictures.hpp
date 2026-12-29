/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenuPictures.hpp
What GraffitiMenuPictures.cpp needs: the quads and the sizes of the pictures by tag size.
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

extern CQuadBatch * g_previewQuads[5];
extern CQuadBatch * g_unusedQuad;
extern CQuadBatch * g_tagQuad;
extern DWORD * g_savedPixels;   // 0x100000 bytes, a copy of the pixels of canvasSurface
extern WORD * g_savedThumbnail;  // 0x2000 bytes
extern WORD * g_savedPicture;    // 0x80000 bytes
extern UINT g_picturePixelCounts[];    // by tag size

struct GraffitiSize { int w; int h; };
struct GraffitiPlace { float x; float y; float scale; };
struct GraffitiPixels { UINT pitch; UINT cols; UINT rows; UINT step; };
extern GraffitiVertex g_previewVertices[8]; // drawn through g_previewQuads
extern GraffitiVertex g_tagQuadVertices[4];    // drawn through g_tagQuad
extern GraffitiSize  g_tagPictureSizes[];     // by tag size
extern GraffitiPos   g_picturePositions[];     // by tag size
extern GraffitiPlace g_previewPlaces[];
extern float g_tagQuadWidths[];
extern float g_tagQuadHeights[];
extern float g_tagQuadTexWidths[];
extern float g_tagQuadTexHeights[];
extern GraffitiSize  g_renderSizes[];
extern GraffitiPixels g_pictureSampling[];
extern GraffitiSize  g_filePictureSizes[];

#include "CGraffitiMenu.hpp"

#include "CGraffitiPicker.hpp"

void SetFadeEndColour(DWORD packed, float fSpeed);
int  IsFadeOver();
void drawTextNow(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
// By language
extern char ** g_tagBoardHints[];
extern char ** g_backHintTexts[];

#include "CGraffitiTagBoard.hpp"

#endif
