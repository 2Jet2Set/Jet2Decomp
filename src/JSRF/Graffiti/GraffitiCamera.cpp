/* JSRF Decompilation: JSRF/Graffiti/GraffitiCamera.cpp
CGraffitiCamera, the camera and the lights of the graffiti menu's scene.
*/

#include "GraffitiCamera.hpp"
#include "CGraffitiMenu.hpp"
#include "../Effect/LightStack.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

extern D3DRECT g_graffitiViewport;

// Address: 0x00120370
// Status: matching
CGraffitiCamera::CGraffitiCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->SetFarViewCamera();
	this->farEye.x = 0.0f;
	this->farEye.y = 0.0f;
	this->farEye.z = 3001.0f;
	this->farTarget.x = 0.0f;
	this->farTarget.y = 0.0f;
	this->farTarget.z = 3000.0f;
}

// Address: 0x00120170
// Status: matching
// Not declared in the original: the implicit destructor.
CGraffitiCamera::~CGraffitiCamera() {
}

// Address: 0x00120180
// Status: matching
// Sets the lights and the camera of the menu's scene and draws it. While a page is picked (states 4 and 8 of the
// menu) the view is the narrow one. LookAt stays in both arms: behind them the function compiles differently.
void CGraffitiCamera::DrawListDefault(unsigned phase) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	D3DVECTOR * target = &this->target;
	g_lightStack.LoadLightSettings(target);
	LightSettings light;
	g_lightStack.CopyDefaultPart(&light);
	light.fogEnable = FALSE;
	light.shadowColour2 = 0xFFFFFF;
	light.shadowColour1 = 0xFFFFFF;
	if (menu->state == CGraffitiMenu::STATE_PICK_PAGE || menu->state == CGraffitiMenu::STATE_OPEN_PAGE) {
		light.lightColour = 0xFFFFFF;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.ambient = 0x644600;
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		g_pMGameGLInterface->setViewport(&g_graffitiViewport);
		g_pMGameGLInterface->SetProjection(0x2D8, 1.0f, 4000.0f);
		LookAt(&this->eye.x, &target->x, 0);
	} else {
		light.lightColour = 0xFFFFFF;
		light.lightDirection1.x = 1.0f;
		light.lightDirection1.y = -0.75f;
		light.lightDirection1.z = 0.3f;
		light.ambient = 0x4D5E89;
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		g_pMGameGLInterface->setViewport(&g_graffitiViewport);
		g_pMGameGLInterface->SetProjection(0x18E3, 1.0f, 20000.0f);
		LookAt(&this->eye.x, &target->x, 0);
	}
	g_lpActMan->DrawChildren();
}

// Address: 0x001202E0
// Status: matching
// Looks along the z axis from the origin with the wide view.
void CGraffitiCamera::SetFarViewCamera() {
	g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	this->eye.x = 0.0f;
	this->eye.y = 0.0f;
	this->eye.z = 0.0f;
	this->target.x = 0.0f;
	this->target.y = 0.0f;
	this->target.z = 3000.0f;
	g_pMGameGLInterface->setViewport(&g_graffitiViewport);
	g_pMGameGLInterface->SetProjection(0x18E3, 1.0f, 20000.0f);
	LookAt(&this->eye.x, &this->target.x, 0);
}

// Address: 0x00120400
// Status: matching
// CGraffitiCamera::`scalar_deleting_destructor', generated with the vtable.

extern D3DRECT g_graffitiViewport;
