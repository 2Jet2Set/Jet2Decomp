/* JSRF Decompilation: JSRF/Menu/CFullScreenView.cpp
CFullScreenView, the full screen view that the text renderer is drawn in; ActSequence::Init makes it.
*/

#include <string.h>
#include "../Event/Action.hpp"
#include "../Effect/LightStack.hpp"
#include "CFullScreenView.hpp"
#include "../Effect/CLensFlare.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Address: 0x0001DAF0
// Status: matching
// Sets the camera (at the origin, looking along z), the full screen, and the light that the children are
// drawn with: white, along z, without fog.
CFullScreenView::CFullScreenView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	LightSettings light;
	memset(&light, 0, sizeof(light));
	this->cameraPosition[0] = 0.0f;
	this->cameraPosition[1] = 0.0f;
	this->cameraPosition[2] = 0.0f;
	this->cameraTarget[0] = 0.0f;
	this->cameraTarget[1] = 0.0f;
	this->cameraTarget[2] = 3000.0f;
	this->m_Viewport.x1 = 0;
	this->m_Viewport.y1 = 0;
	this->m_Viewport.x2 = 640;
	this->m_Viewport.y2 = 480;
	this->m_dwZSort = 0xF;
	this->childActID = 0;
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0;
	g_lightStack.SetBasePart(&light);
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
}

// Address: 0x0001DA20
// Status: matching
// Deletes the child it made, if any.
CFullScreenView::~CFullScreenView() {
	if (this->childActID != eACTID_ACTSEQUENCE) {
		CActBase * action = g_lpActMan->GetAction((eACTID)this->childActID);
		if (action != NULL) {
			action->SetDelete(action);
			action->SetDeleteChild(action->m_lpChild);
		}
	}
}

// Address: 0x0001DAA0
// Status: matching
// The viewport of the object, the projection, the camera, then the children.
void CFullScreenView::DrawListDefault(unsigned phase) {
	g_pMGameGLInterface->setViewport(&this->m_Viewport);
	g_pMGameGLInterface->SetProjection(0x3555, 1.0f, 4000.0f);
	LookAt(this->cameraPosition, this->cameraTarget, 0);
	g_lpActMan->DrawChildren();
}

// Address: 0x0001DC00
// Status: matching
// CFullScreenView::`scalar_deleting_destructor', generated with the
// constructor.
