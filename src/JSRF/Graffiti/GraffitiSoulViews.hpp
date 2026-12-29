/* JSRF Decompilation: JSRF/Graffiti/GraffitiSoulViews.hpp
The cameras that show a graffiti soul which appears and one that is taken.
*/

#ifndef GRAFFITISOULVIEWS_HPP
#define GRAFFITISOULVIEWS_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // GraffitiSoul, and the types of CMysteryTapeCollectView::Exec0FreezeCam
#include <xtl.h>

// The full screen, the viewport of each view
extern D3DRECT fullscreenViewport;

int AngleDiff(int a, int b);

// The view of a graffiti soul that appears (vtable 0x001CA5F0): the camera flies from cameraPos1 to
// cameraPos2, looking at the soul, and stays there for a moment.
struct CGraffitiSoulSpawnView : CDrawBase {
	enum {
		STAGE_FLIES,
		STAGE_STAYS
	};

	D3DVECTOR position;         // 0x98, what it looks at
	D3DVECTOR cameraPos1;       // 0xA4
	D3DVECTOR cameraPos2;       // 0xB0
	int       rollStart;        // 0xBC, of the camera
	int       rollEnd;          // 0xC0
	int       fieldOfView;      // 0xC4, 0x471C, 100 degrees
	float     progress;         // 0xC8, 0 to 1
	float     progressStep;     // 0xCC, a frame
	unsigned  stage;            // 0xD0, STAGE_
	unsigned  framesLeft;       // 0xD4, of the stage: 90, then 30

	CGraffitiSoulSpawnView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, GraffitiSoul * soul);
	virtual ~CGraffitiSoulSpawnView();

	void PlaceCamera();

	virtual void Exec0FreezeCam();

	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
};

// The view of a graffiti soul that is collected (vtable 0x001CA630)
struct CGraffitiSoulCollectView : CDrawBase {
	void * m_lpvMiscFile; // 0x98, the animation of the camera
	float  animFrame;      // of the camera animation
	BOOL   soundPlayed;
	DWORD  m_dwSoulID;    // 0xA4

	CGraffitiSoulCollectView(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD dwSoulID);
	virtual ~CGraffitiSoulCollectView();

	virtual void Exec0FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
};

void createGraffitiSoulCollectView(CActBase * lpParent, DWORD dwSoulID);
void SpawnGraffitiSoulView(CActBase * mssn, GraffitiSoul * soul);

#endif
