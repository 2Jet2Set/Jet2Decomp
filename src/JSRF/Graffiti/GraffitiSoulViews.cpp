/* JSRF Decompilation: JSRF/Graffiti/GraffitiSoulViews.cpp
CGraffitiSoulSpawnView and CGraffitiSoulCollectView, the camera views for a graffiti soul that appears and for
one that the player collects.
*/

#include "GraffitiSoulViews.hpp"
#include "../Files/SaveData.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Address: 0x00042B00
// Status: matching
// Defined first: behind the destructor the functions of the file come out in another order.
CGraffitiSoulSpawnView::CGraffitiSoulSpawnView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, GraffitiSoul * soul) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->position.x   = soul->position.x;
	this->position.y   = soul->position.y;
	this->position.z   = soul->position.z;
	this->cameraPos1.x = soul->appearCameraPos1.x;
	this->cameraPos1.y = soul->appearCameraPos1.y;
	this->cameraPos1.z = soul->appearCameraPos1.z;
	this->cameraPos2.x = soul->appearCameraPos2.x;
	this->cameraPos2.y = soul->appearCameraPos2.y;
	this->cameraPos2.z = soul->appearCameraPos2.z;

	this->fieldOfView = 0x471C;
	this->rollStart = 0x9BE;
	this->rollEnd = -0xC83;

	this->m_Viewport = fullscreenViewport;

	this->progress = 0.0f;
	this->progressStep = 1.0f / 90.0f;
	this->stage = STAGE_FLIES;
	this->framesLeft = 90;

	g_lpActMan->setFreezeCamNextFrame(TRUE);
}

// Address: 0x00042C20
// Status: matching
// CGraffitiSoulSpawnView::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00042C40
// Status: matching
// Shows a graffiti soul that has appeared; the mission calls it.
void SpawnGraffitiSoulView(CActBase * mssn, GraffitiSoul * soul) {
	new CGraffitiSoulSpawnView(mssn, eACTID_NOTINDEXED, eACTFLAG_CAMERA, soul);
}

// Address: 0x00042820
// Status: matching
CGraffitiSoulSpawnView::~CGraffitiSoulSpawnView() {
	g_lpActMan->setFreezeCamNextFrame(FALSE);
}

// Address: 0x00042880
// Status: matching
void CGraffitiSoulSpawnView::Exec0FreezeCam() {
	this->SaveLastCamera();
}

// Address: 0x00042890
// Status: matching
// Moves the camera from the soul's first camera place to its second, slowing down, and rolls it on the way.
void CGraffitiSoulSpawnView::PlaceCamera() {
	float t = 1.0f - this->progress;
	float s = 1.0f - t * t;

	D3DVECTOR pos;
	pos.x = (this->cameraPos2.x - this->cameraPos1.x) * s + this->cameraPos1.x;
	pos.y = (this->cameraPos2.y - this->cameraPos1.y) * s + this->cameraPos1.y;
	pos.z = (this->cameraPos2.z - this->cameraPos1.z) * s + this->cameraPos1.z;

	int roll = (int)(AngleDiff(this->rollStart, this->rollEnd) * s) + this->rollStart;

	this->cameraPosition[0] = pos.x;
	this->cameraPosition[1] = pos.y;
	this->cameraPosition[2] = pos.z;
	this->cameraTarget[0] = this->position.x;
	this->cameraTarget[1] = this->position.y;
	this->cameraTarget[2] = this->position.z;
	this->cameraFov    = this->fieldOfView;
	this->cameraRoll    = roll;
}

void CGraffitiSoulSpawnView::DrawListFreezeCam(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_AFTERCAMERA:
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		g_lpActMan->DrawChildren();
		break;
	case eDRAWPHASE_CAMERA:
		if (g_texIndex != -1) {
			g_texIndex = -1;
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
		}
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		LookAt(this->cameraPosition, this->cameraTarget, this->cameraRoll);
		g_stageRegions.UpdateVisibleRegions((D3DVECTOR *)this->cameraPosition);
		g_lightStack.LoadLightSettings((D3DVECTOR *)this->cameraPosition);
		g_lightStack.ApplyPartLights(FALSE);
		g_lpActMan->DrawChildren();
		break;
	}
}

// Address: 0x00042970
// Status: matching
CGraffitiSoulCollectView::CGraffitiSoulCollectView(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD dwSoulID) :
	CDrawBase(lpParent, ActID, Flags) {
	this->m_Viewport    = fullscreenViewport;
	this->m_lpvMiscFile = FileGet(eFILETYPE_MISC, 0, eMISCDATA_CAMERAMOTION, 0);
	this->animFrame      = 0;
	this->soundPlayed      = 0;
	this->m_dwSoulID    = dwSoulID;
	g_lpActMan->setFreezeCamNextFrame(TRUE);
}

// Plays the sound once and moves the camera around the player by the camera animation; the view
// deletes itself at its end.
inline void CGraffitiSoulCollectView::Exec0FreezeCam() {
	if (this->soundPlayed == FALSE) {
		playSound(eSFXFILE_P_CMN, 0x17, NULL);
		this->soundPlayed = TRUE;
	}
	this->SaveLastCamera();

	CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(eACTID_PLAYERINPUT_MIN);
	if (state == NULL) {
		return;
	}
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
	if (player == NULL) {
		return;
	}

	CameraBlock in;
	CameraBlock out;

	PushIdentityMatrix();
	TranslateCoord(&player->position.x);
	RotateX(player->drawAngles[0]);
	RotateZ(player->drawAngles[2]);
	RotateY(player->drawAngles[1] + 0x8000);

	void * file = this->m_lpvMiscFile;
	in.position.x  = 0.0f;
	in.position.y  = 0.0f;
	in.position.z  = 0.0f;
	in.target.x = 0.0f;
	in.target.y = 0.0f;
	in.target.z = 1.0f;
	in.roll    = 0x3555;
	in.fov    = 0;
	if (file != NULL) {
		SampleCameraAnim(&in, (CameraAnim *)file, this->animFrame, &out);
		if (AdvanceFrame((CameraAnim *)file, &this->animFrame, 1.0f, 1)) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else {
		out = in;
	}
	PopMatrix();

	this->cameraPosition[0] = out.position.x;
	this->cameraPosition[1] = out.position.y;
	this->cameraPosition[2] = out.position.z;
	this->cameraTarget[0] = out.target.x;
	this->cameraTarget[1] = out.target.y;
	this->cameraTarget[2] = out.target.z;
	this->cameraFov    = out.fov;
	this->cameraRoll    = out.roll;
}

// Address: 0x00042CA0
// Status: matching
// CGraffitiSoulCollectView::`scalar_deleting_destructor'.

// Address: 0x001F8C38
int g_soulIdToStageIndex[286] = {
	-1, -1, -1, -1, 4, 4, 2, 2,
	3, 6, 6, 0xb, 7, -1, 7, 9,
	9, 5, 8, -1, 8, 0xf, 0xe, 0xe,
	-1, 0xc, 0xc, 0xa, -1, -1, -1, -1,
	-1, 4, 4, 2, 3, 3, 6, 6,
	0xb, 7, 7, 9, 5, 5, 8, -1,
	8, 0xf, 0xe, 0xe, -1, 0xc, 0xc, 0xa,
	-1, -1, -1, -1, 4, 4, 2, 3,
	3, -1, 6, 0xb, 0xb, 7, 7, 9,
	5, 5, -1, 8, 0xf, -1, 0xf, 0xe,
	0xe, 0xc, 0xa, 0xa, -1, -1, -1, -1,
	-1, -1, -1, 4, 2, 2, 3, 3,
	6, 0xb, 0xb, 7, 9, 9, 5, 5,
	8, 0xf, 0xf, 0xe, 0xc, 0xc, 0xa, 0xa,
	-1, -1, -1, -1, 4, -1, 2, -1,
	2, 3, 6, 6, -1, 0xb, 0xb, 7,
	9, 9, 5, 8, 8, 0xf, 0xf, 0xe,
	0xc, 0xc, 0xa, 0xa, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1, -1, -1,
	-1, -1, -1, -1, -1, -1
};

// Address: 0x001F90B0
D3DRECT fullscreenViewport = { 0, 0, 640, 480 };

// Address: 0x00042A30
// Status: matching
CGraffitiSoulCollectView::~CGraffitiSoulCollectView() {
	g_SaveData.SetSoulCollected(this->m_dwSoulID);
	g_lpActMan->setFreezeCamNextFrame(FALSE);
}

void CGraffitiSoulCollectView::DrawListFreezeCam(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_AFTERCAMERA:
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		g_lpActMan->DrawChildren();
		break;
	case eDRAWPHASE_CAMERA:
		if (g_texIndex != -1) {
			g_texIndex = -1;
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
		}
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		LookAt(this->cameraPosition, this->cameraTarget, this->cameraRoll);
		g_stageRegions.UpdateVisibleRegions((D3DVECTOR *)this->cameraPosition);
		g_lightStack.LoadLightSettings((D3DVECTOR *)this->cameraPosition);
		g_lightStack.ApplyPartLights(FALSE);
		g_lpActMan->DrawChildren();
		break;
	}
}

// Address: 0x00042AA0
// Status: matching
// Shows the soul that the player has collected; its destructor puts the soul into the save data.
void createGraffitiSoulCollectView(CActBase * lpParent, DWORD dwSoulID) {
	new CGraffitiSoulCollectView(lpParent, eACTID_NOTINDEXED, eACTFLAG_CAMERA, dwSoulID);
}

// Moves the camera for 90 frames, holds it for 30, then deletes the view.
inline void CGraffitiSoulSpawnView::Exec1FreezeCam() {
	switch (this->stage) {
		case STAGE_FLIES:
			this->progress += this->progressStep;
			if (this->progress > 1.0f) {
				this->progress = 1.0f;
			}
			if (this->framesLeft > 0 && --this->framesLeft == 0) {
				this->stage = STAGE_STAYS;
				this->framesLeft = 30;
			}
			break;
		case STAGE_STAYS:
			if (this->framesLeft > 0 && --this->framesLeft == 0) {
				this->SetDelete(this);
				this->SetDeleteChild(this->m_lpChild);
			}
			break;
	}
	this->PlaceCamera();
}
