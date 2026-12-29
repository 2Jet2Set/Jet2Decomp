/* JSRF Decompilation: JSRF/Menu/CCharacterGridSearch.hpp
The headers of the character grid's cursors and labels, and CEndingPictures with its pictures and quads.
*/

#ifndef CCHARACTERGRIDSEARCH_HPP
#define CCHARACTERGRIDSEARCH_HPP

#include "CCharacterGridTypes.hpp"

#include "CGridCursor.hpp"

#include "CGridLabel.hpp"

#include "../Mission/CProgress.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Mission/CProgressObject.hpp"

// For CEndingPictures
extern MenuVertex g_endingPictureVertices[10][4]; // one quad a picture
extern MenuVertex g_endingFadeVertices[2];
extern CQuadBatch * g_endingPictureQuads[10];
extern CQuadBatch * g_endingFadeQuad;

// eGLOBAL, by player
extern UINT g_playerPadGlobalIds[4];

// The pictures of the ending (vtable 0x001CCAE0): ten halves of five textures that scroll and are
// faded in one after the other
struct CEndingPictures : CActBase {
	enum {
		STATE_NEW,
		STATE_SCROLLS,
		STATE_GOES_BLACK,
		STATE_PICTURES_FADE,
		STATE_WAITS_FOR_FADE, // nothing sets it
		STATE_DONE
	};

	int   state;
	float time;
	float pictureY[10];  // by picture
	float pictureAlpha;
	float fadeAlpha;
	float scrollSpeed;
	DWORD minuteTick;
	DWORD secondTick;
	DWORD frameTick;

	CEndingPictures(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CEndingPictures();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);

	void CreateQuads();
	void ReleaseQuads();
	void DrawImageHalf(UINT index, float x, float y, D3DCOLOR colour);
	void FillScreen(D3DCOLOR colour);
};

#endif
