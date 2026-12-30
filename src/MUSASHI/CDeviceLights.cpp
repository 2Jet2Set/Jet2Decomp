/* JSRF Decompilation: MUSASHI/CDeviceLights.cpp
The lights of the device behind the scene's own light 0: a table that is filled and switched here.
*/

#include "fold_CDeviceLights.h"
#include "MGameGL.hpp"

// Address: 0x00264E6C
LightSlot * * g_pointLightList = 0;
// Address: 0x00264E70
LightSlot * g_lightTable = 0;
// Address: 0x00264E74
UINT g_lightTableCount = 0;

// Address: 0x001536E0
// Status: matching
HRESULT __stdcall CMGameGL::CreateLights(UINT count, CDeviceLights * * out) {
	CDeviceLights * lights = new CDeviceLights;
	if (lights != NULL) {
		HRESULT hr = lights->QueryInterface(IID_CDeviceLights, (void * *)out);
		if (hr >= 0) {
			hr = lights->AllocLightTable(count);
			if (hr >= 0) {
				return 0;
			}
		}
		delete lights;
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x00152DE0
// Status: matching
// 1 when the light isn't in use.
HRESULT __stdcall CDeviceLights::FreeLight(UINT index) {
	if (index < g_lightTableCount) {
		if (g_lightTable[index].light.Type != 0) {
			memset(&g_lightTable[index], 0, sizeof(LightSlot));
			return D3DDevice_LightEnable(index + 1, FALSE);
		}
		return 1;
	}
	return E_INVALIDARG;
}

// Address: 0x00152E30
// Status: matching
// -1 frees all.
HRESULT __stdcall CDeviceLights::FreeLights(int index) {
	if (index == -1) {
		for (UINT i = 0; i < g_lightTableCount; i++) {
			if (i < g_lightTableCount) {
				LightSlot * slot = &g_lightTable[i];
				if (slot->light.Type != 0) {
					memset(slot, 0, sizeof *slot);
					D3DDevice_LightEnable(i + 1, FALSE);
				}
			}
		}
		return 0;
	}
	return this->FreeLight(index);
}

// Address: 0x00152E90
// Status: matching
// what is an eLIGHTPROPERTY.
HRESULT __stdcall CDeviceLights::GetLightProperty(UINT index, UINT what, DWORD * out) {
	D3DLIGHT8 * light = &g_lightTable[index].light;
	switch (what) {
	case eLIGHTPROPERTY_RANGE:
		*(float *)out = light->Range;
		return 0;
	case eLIGHTPROPERTY_POSITION:
		*(float *)&out[0] = light->Position.x;
		*(float *)&out[1] = light->Position.y;
		*(float *)&out[2] = light->Position.z;
		return 0;
	case eLIGHTPROPERTY_COLOURS:
		out[0] = this->PackColourRGB((D3DVECTOR *)&light->Diffuse);
		out[1] = this->PackColourRGB((D3DVECTOR *)&light->Specular);
		return 0;
	case eLIGHTPROPERTY_ATTENUATION: {
		float attenuation = light->Attenuation2;
		float range = light->Range;
		*(float *)out = ReciprocalEstimate(range * range * attenuation);
		return 0;
	}
	case eLIGHTPROPERTY_ALL:
		out[0] = this->PackColourRGB((D3DVECTOR *)&light->Diffuse);
		out[1] = this->PackColourRGB((D3DVECTOR *)&light->Specular);
		*(float *)&out[2] = light->Position.x;
		*(float *)&out[3] = light->Position.y;
		*(float *)&out[4] = light->Position.z;
		*(float *)&out[5] = light->Range;
		{
			float attenuation = light->Attenuation2;
			float range = light->Range;
			*(float *)&out[6] = ReciprocalEstimate(range * range * attenuation);
		}
		return 0;
	case eLIGHTPROPERTY_DIRECTION:
		*(float *)&out[0] = light->Direction.x;
		*(float *)&out[1] = light->Direction.y;
		*(float *)&out[2] = light->Direction.z;
		break;
	}
	return 0;
}

// Address: 0x00152FE0
// Status: matching
// Hands the positions of the point lights to the device in view space. The position in the world is kept in the light's
// direction, which a point light has no use for. The index -1 is all of them.
HRESULT __stdcall CDeviceLights::TransformLights(int index) {
	if (index == -1) {
		for (UINT i = 0; i < g_lightTableCount; i++) {
			D3DLIGHT8 * light = &g_lightTable[i].light;
			if (light->Type == D3DLIGHT_POINT) {
				TransformVertex(&light->Position, &light->Direction);
				D3DDevice_SetLight(i + 1, light);
			}
		}
		return 0;
	}
	if ((UINT)index < g_lightTableCount) {
		D3DLIGHT8 * light = &g_lightTable[index].light;
		if (light->Type == D3DLIGHT_POINT) {
			TransformVertex(&light->Position, &light->Direction);
			return D3DDevice_SetLight(index + 1, light);
		}
	}
	return E_INVALIDARG;
}

// Address: 0x00153080
// Status: matching
void __stdcall CDeviceLights::SetLightEnabled(UINT index, BOOL enable) {
	if (enable) {
		if (g_lightTable[index].enabled == 0 && D3DDevice_LightEnable(index + 1, TRUE) >= 0) {
			g_lightTable[index].enabled = 1;
		}
	} else if (g_lightTable[index].enabled != 0 && D3DDevice_LightEnable(index + 1, FALSE) >= 0) {
		g_lightTable[index].enabled = 0;
	}
}

// Address: 0x001530F0
// Status: matching
// The index -1 is all of them.
HRESULT __stdcall CDeviceLights::SetLightsEnabled(int index, BOOL enable) {
	if (index == -1) {
		for (UINT i = 0; i < g_lightTableCount; i++) {
			if (g_lightTable[i].light.Type != 0) {
				this->SetLightEnabled(i, enable);
			}
		}
		return 0;
	}
	if ((UINT)index < g_lightTableCount && g_lightTable[index].light.Type != 0) {
		this->SetLightEnabled(index, enable);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00153180
// Status: matching
// Does the sphere reach into the light's range?
static __declspec(naked) BOOL __cdecl IsSphereInLightRange(D3DLIGHT8 * light, Sphere * sphere) {
__asm {
	mov ecx, dword ptr [esp + 4]
	mov edx, dword ptr [esp + 8]
	movss xmm0, dword ptr [ecx + 0x34]
	subss xmm0, dword ptr [edx]
	movss xmm1, dword ptr [ecx + 0x38]
	subss xmm1, dword ptr [edx + 4]
	movss xmm2, dword ptr [ecx + 0x3c]
	subss xmm2, dword ptr [edx + 8]
	movss xmm3, dword ptr [ecx + 0x4c]
	addss xmm3, dword ptr [edx + 0xc]
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	mulss xmm3, xmm3
	addss xmm0, xmm1
	addss xmm0, xmm2
	xor ecx, ecx
	mov eax, 1
	comiss xmm0, xmm3
	cmova eax, ecx
	ret
	ALIGN 16
}
}

// Address: 0x001531E0
// Status: matching
// Fills g_pointLightList and returns how many there are.
int __stdcall CDeviceLights::ListEnabledPointLights() {
	LightSlot * * list = g_pointLightList;
	for (UINT i = 0; i < g_lightTableCount; i++) {
		LightSlot * slot = &g_lightTable[i];
		if (slot->enabled && slot->light.Type == D3DLIGHT_POINT) {
			*list++ = slot;
		}
	}
	*list = NULL;
	return list - g_pointLightList;
}

// Address: 0x00153240
// Status: matching
// Leaves only those lights of the list on that reach the sphere, and returns their number.
int __stdcall CDeviceLights::UpdateLightsForSphere(Sphere * sphere) {
	LightSlot * * list = g_pointLightList;
	int count = 0;
	for (LightSlot * slot = *list; slot != NULL; slot = *++list) {
		if (IsSphereInLightRange(&slot->light, sphere)) {
			D3DDevice_LightEnable(slot->index + 1, TRUE);
			count++;
		} else {
			D3DDevice_LightEnable(slot->index + 1, FALSE);
		}
	}
	return count;
}

// Address: 0x001532A0
// Status: matching
// Returns the number of the lights.
int __stdcall CDeviceLights::EnableListedLights() {
	LightSlot * * list = g_pointLightList;
	for (LightSlot * slot = *list; slot != NULL; slot = *++list) {
		D3DDevice_LightEnable(slot->index + 1, TRUE);
	}
	*g_pointLightList = NULL;
	return list - g_pointLightList;
}

// Address: 0x001532F0
// Status: matching
ULONG __stdcall CDeviceLights::AddRef() {
	return ++this->refCount;
}

// Address: 0x00153300
// Status: matching
HRESULT __stdcall CDeviceLights::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CDeviceLights)) {
		*ppvObject = this;
		this->AddRef();
		return 0;
	}
	*ppvObject = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00153340
// Status: matching
// Fails when there is a table already: only one object can have lights.
HRESULT __stdcall CDeviceLights::AllocLightTable(UINT count) {
	if (g_pointLightList == NULL) {
		if (count != 0) {
			UINT size = count * (sizeof(LightSlot) + sizeof(LightSlot *));
			LightSlot * table = (LightSlot *)AllocZeroedMemory(size);
			if (table != NULL) {
				g_lightTableCount = count;
				g_lightTable = table;
				g_pointLightList = (LightSlot * *)(table + count);
				g_gameGL->AddResource(this);
				return 0;
			}
			return E_OUTOFMEMORY;
		}
		return E_INVALIDARG;
	}
	return CO_E_ALREADYINITIALIZED;
}

// Address: 0x001533D0
// Status: matching
HRESULT __stdcall CDeviceLights::SetLightFromDesc(UINT index, LightDesc * desc, BOOL enable) {
	if (index < g_lightTableCount && desc != NULL) {
		D3DLIGHT8 light;
		memset(&light, 0, sizeof light);
		if (desc->flags & eLIGHT_DIRECTIONAL) {
			light.Type = D3DLIGHT_DIRECTIONAL;
			light.Attenuation0 = 1.0f;
		} else {
			light.Type = D3DLIGHT_POINT;
			light.Attenuation0 = 0.0f;
			light.Attenuation1 = 0.0f;
			float attenuation = desc->attenuation;
			float range = desc->range;
			light.Attenuation2 = ReciprocalEstimate(range * range * attenuation);
		}
		UnpackColourRGBScaled((D3DVECTOR *)&light.Diffuse, desc->diffuse);
		UnpackColourRGBScaled((D3DVECTOR *)&light.Specular, desc->specular);
		light.Position.x = desc->position.x;
		light.Position.y = desc->position.y;
		light.Position.z = desc->position.z;
		light.Direction.x = desc->position.x;
		light.Direction.y = desc->position.y;
		light.Direction.z = desc->position.z;
		light.Range = desc->range;
		light.Falloff = 1.0f;
		HRESULT hr = D3DDevice_SetLight(index + 1, &light);
		if (hr < 0) {
			return hr;
		}
		g_lightTable[index].light = light;
		if (D3DDevice_LightEnable(index + 1, enable) >= 0 && enable) {
			g_lightTable[index].enabled = 1;
			g_lightTable[index].index = index;
		}
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00153520
// Status: matching
// what as in GetLightProperty; 2 and 5 set the position and the direction.
HRESULT __stdcall CDeviceLights::SetLightProperty(UINT index, UINT what, DWORD data) {
	D3DLIGHT8 * light = &g_lightTable[index].light;
	switch (what) {
	case eLIGHTPROPERTY_RANGE:
		light->Range = *(float *)&data;
		break;
	case eLIGHTPROPERTY_COLOURS:
		UnpackColourRGBScaled((D3DVECTOR *)&light->Diffuse, ((DWORD *)data)[0]);
		UnpackColourRGBScaled((D3DVECTOR *)&light->Specular, ((DWORD *)data)[1]);
		break;
	case eLIGHTPROPERTY_ATTENUATION: {
		float attenuation = *(float *)&data;
		light->Attenuation2 = ReciprocalEstimate(light->Range * light->Range * attenuation);
		break;
	}
	case eLIGHTPROPERTY_ALL: {
		LightDesc * desc = (LightDesc *)data;
		UnpackColourRGBScaled((D3DVECTOR *)&light->Diffuse, desc->diffuse);
		UnpackColourRGBScaled((D3DVECTOR *)&light->Specular, desc->specular);
		if (light->Type == D3DLIGHT_POINT) {
			light->Position.x = desc->position.x;
			light->Position.y = desc->position.y;
			light->Position.z = desc->position.z;
		} else {
			light->Direction.x = desc->position.x;
			light->Direction.y = desc->position.y;
			light->Direction.z = desc->position.z;
		}
		light->Range = desc->range;
		float attenuation = desc->attenuation;
		float range = desc->range;
		light->Attenuation2 = ReciprocalEstimate(range * range * attenuation);
		break;
	}
	case eLIGHTPROPERTY_POSITION:
	case eLIGHTPROPERTY_DIRECTION: {
		D3DVECTOR * position = (D3DVECTOR *)data;
		light->Position.x = position->x;
		light->Position.y = position->y;
		light->Position.z = position->z;
		light->Direction.x = position->x;
		light->Direction.y = position->y;
		light->Direction.z = position->z;
		break;
	}
	}
	return D3DDevice_SetLight(index + 1, light);
}

// Address: 0x00153670
// Status: matching
ULONG __stdcall CDeviceLights::Release() {
	if (--this->refCount == 0) {
		if (g_lightTable != NULL) {
			FreeMemory(g_lightTable);
			g_lightTable = NULL;
			g_lightTableCount = 0;
			g_pointLightList = NULL;
			g_gameGL->RemoveResource(this);
		}
		delete this;
		return 0;
	}
	return this->refCount;
}
