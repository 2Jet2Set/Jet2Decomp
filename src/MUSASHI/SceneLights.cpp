/* JSRF Decompilation: MUSASHI/SceneLights.cpp
The directional light of the scene, light 0 of the device.
*/

#include "MGameGL.hpp"

// Address: 0x00264CA0
SceneLighting g_sceneLighting = { { (D3DLIGHTTYPE)0 } };

// Address: 0x0014FA40
// Status: matching
HRESULT __stdcall CMGameGL::SetLight(D3DVECTOR * direction, D3DCOLOR colour) {
	g_sceneLighting.light.Direction.x = direction->x;
	g_sceneLighting.light.Direction.y = direction->y;
	g_sceneLighting.light.Direction.z = direction->z;
	vNormalized(&g_sceneLighting.light.Direction, &g_sceneLighting.light.Direction);
	g_sceneLighting.direction.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.direction.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.direction.z = g_sceneLighting.light.Direction.z;
	g_sceneLighting.halfVector.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.halfVector.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.halfVector.z = g_sceneLighting.light.Direction.z + 1.0f;
	vNormalized((D3DVECTOR *)&g_sceneLighting.halfVector, (D3DVECTOR *)&g_sceneLighting.halfVector);
	UnpackColourRGBScaled((D3DVECTOR *)&g_sceneLighting.light.Diffuse, colour);
	UnpackColourRGB((D3DVECTOR *)&g_sceneLighting.light.Specular, colour);
	g_sceneLighting.diffuse.r = g_sceneLighting.light.Diffuse.r;
	g_sceneLighting.diffuse.g = g_sceneLighting.light.Diffuse.g;
	g_sceneLighting.diffuse.b = g_sceneLighting.light.Diffuse.b;
	D3DDevice_SetLight(0, &g_sceneLighting.light);
	return D3DDevice_LightEnable(0, colour != 0);
}

// Address: 0x0014FB20
// Status: matching
HRESULT __stdcall CMGameGL::setLightDirection(D3DVECTOR * direction) {
	g_sceneLighting.light.Direction.x = direction->x;
	g_sceneLighting.light.Direction.y = direction->y;
	g_sceneLighting.light.Direction.z = direction->z;
	vNormalized(&g_sceneLighting.light.Direction, &g_sceneLighting.light.Direction);
	g_sceneLighting.direction.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.direction.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.direction.z = g_sceneLighting.light.Direction.z;
	g_sceneLighting.halfVector.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.halfVector.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.halfVector.z = g_sceneLighting.light.Direction.z + 1.0f;
	vNormalized((D3DVECTOR *)&g_sceneLighting.halfVector, (D3DVECTOR *)&g_sceneLighting.halfVector);
	return D3DDevice_SetLight(0, &g_sceneLighting.light);
}

// Address: 0x0014FBB0
// Status: matching
HRESULT __stdcall CMGameGL::setLightColour(D3DCOLOR colour) {
	UnpackColourRGBScaled((D3DVECTOR *)&g_sceneLighting.light.Diffuse, colour);
	UnpackColourRGB((D3DVECTOR *)&g_sceneLighting.light.Specular, colour);
	g_sceneLighting.diffuse.r = g_sceneLighting.light.Diffuse.r;
	g_sceneLighting.diffuse.g = g_sceneLighting.light.Diffuse.g;
	g_sceneLighting.diffuse.b = g_sceneLighting.light.Diffuse.b;
	D3DDevice_SetLight(0, &g_sceneLighting.light);
	return D3DDevice_LightEnable(0, colour != 0);
}

// Address: 0x0014FC20
// Status: matching
// White light from (1, -1, 1), no ambient light
HRESULT CMGameGL::ResetLighting(void * unused) {
	memset(&g_sceneLighting, 0, sizeof(g_sceneLighting));
	g_sceneLighting.light.Type = D3DLIGHT_DIRECTIONAL;
	g_sceneLighting.light.Diffuse.r = 1.0f;
	g_sceneLighting.light.Diffuse.g = 1.0f;
	g_sceneLighting.light.Diffuse.b = 1.0f;
	g_sceneLighting.light.Specular.r = 1.0f;
	g_sceneLighting.light.Specular.g = 1.0f;
	g_sceneLighting.light.Specular.b = 1.0f;
	g_sceneLighting.light.Ambient.r = 0.0f;
	g_sceneLighting.light.Ambient.g = 0.0f;
	g_sceneLighting.light.Ambient.b = 0.0f;
	g_sceneLighting.light.Attenuation0 = 1.0f;
	g_sceneLighting.light.Direction.x = 1.0f;
	g_sceneLighting.light.Direction.y = -1.0f;
	g_sceneLighting.light.Direction.z = 1.0f;
	vNormalized(&g_sceneLighting.light.Direction, &g_sceneLighting.light.Direction);
	g_sceneLighting.direction.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.direction.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.direction.z = g_sceneLighting.light.Direction.z;
	g_sceneLighting.halfVector.x = g_sceneLighting.light.Direction.x;
	g_sceneLighting.halfVector.y = g_sceneLighting.light.Direction.y;
	g_sceneLighting.halfVector.z = g_sceneLighting.light.Direction.z + 1.0f;
	vNormalized((D3DVECTOR *)&g_sceneLighting.halfVector, (D3DVECTOR *)&g_sceneLighting.halfVector);
	g_sceneLighting.diffuse.r = 1.0f;
	g_sceneLighting.diffuse.g = 1.0f;
	g_sceneLighting.diffuse.b = 1.0f;
	g_sceneLighting.ambient.x = 0.0f;
	g_sceneLighting.ambient.y = 0.0f;
	g_sceneLighting.ambient.z = 0.0f;
	D3DDevice_SetLight(0, &g_sceneLighting.light);
	D3DDevice_LightEnable(0, TRUE);
	D3DDevice_SetRenderState(D3DRS_AMBIENT, 0);
	return 0;
}

// Address: 0x0014FD70
// Status: matching
void CMGameGL::ClearLight() {
	D3DDevice_SetRenderState(D3DRS_LIGHTING, FALSE);
	memset(&g_sceneLighting, 0, sizeof(g_sceneLighting));
}

// Address: 0x0014FDA0
// Status: matching
HRESULT __stdcall CMGameGL::EnableLight(BOOL enable) {
	return D3DDevice_LightEnable(0, enable);
}

// Address: 0x0014FDB0
// Status: matching
void __stdcall CMGameGL::setAmbient(D3DCOLOR colour) {
	D3DDevice_SetRenderState(D3DRS_AMBIENT, colour);
	UnpackColourRGB((D3DVECTOR *)&g_sceneLighting.ambient, colour);
}
