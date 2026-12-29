/* JSRF Decompilation: JSRF/Menu/CCopSpawnView.cpp
CCopSpawnView, the camera that shows where the police arrive.
*/

#include "../Event/EventPlayerTypes.hpp"
#include "../Stage/CStageRegions.hpp"

// Address: 0x0001E280
// Status: matching
CCopSpawnView::CCopSpawnView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CopSpawnData * mssnData) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->position   = mssnData->position;
	this->cameraPos1 = mssnData->cameraPos1;
	this->cameraPos2 = mssnData->cameraPos2;

	this->fieldOfView = 0x471C;
	this->rollStart = 0x9BE;
	this->rollEnd = -0xC83;

	this->m_Viewport = g_fullScreenViewport;

	this->progress = 0.0f;
	this->progressStep = 1.0f / 90.0f;
	this->stage = STAGE_FLIES;
	this->framesLeft = 90;

	g_lpActMan->setFreezeCamNextFrame(TRUE);
}

// Address: 0x0001E3A0
// Status: matching
// CCopSpawnView::`scalar_deleting_destructor', generated with the vtable by
// the constructor.

// Address: 0x0001E140
// Status: matching
CCopSpawnView::~CCopSpawnView() {
	g_lpActMan->setFreezeCamNextFrame(FALSE);
}

inline void CCopSpawnView::Exec0FreezeCam() {
	this->SaveLastCamera();
}

// Address: 0x0001E3C0
// Status: matching
// Moves the camera until its frames are up, then holds it for 30 frames and deletes the view.
void CCopSpawnView::Exec1FreezeCam() {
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

// Eases the camera from the first position to the second, 1 - (1 - t)^2, and rolls it the same way; it looks
// at the place of the spawn.
inline void CCopSpawnView::PlaceCamera() {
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

// Address: 0x0001E1A0
// Status: matching
// Phase 0x13 draws the children through the camera, phase 0x14 once more with the viewport and projection
// only.
void CCopSpawnView::DrawListFreezeCam(unsigned phase) {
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

// Address: 0x0001E460
// Status: matching
// Called from CMission::MakeCopSpawnView. The first parameter is the mission, taken
// as CActBase because CMission is not declared yet.
int createCopSpawnView(CActBase * mssn, CopSpawnData * mssnData) {
	g_lpActMan->GetAction(eACTID_COPSPAWNVIEW);
	new CCopSpawnView(mssn, eACTID_COPSPAWNVIEW, eACTFLAG_CAMERA, mssnData);
	return eACTID_COPSPAWNVIEW;
}


extern D3DRECT g_fullScreenViewport;
// Address: 0x001EBAD0
D3DRECT g_fullScreenViewport = { 0, 0, 0x280, 0x1E0 };
