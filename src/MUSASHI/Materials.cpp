// Pch: MGameGL.hpp
/* JSRF Decompilation: MUSASHI/Materials.cpp
The materials of CMGameGL.
*/

#include "MGameGL.hpp"

// Address: 0x0022E668
D3DMATERIAL8 g_defaultMaterial = { { 1.0f, 1.0f, 1.0f, 1.0f } };
// Address: 0x00264D48
D3DMATERIAL8 * g_material = 0;
// Address: 0x00264D4C
MaterialSlot * g_materialSlots = 0;
// Address: 0x00264D50
UINT g_materialSlotCount = 0;

// The same bits, so 0 isn't -0
#define SAME_BITS(a, b) (*(DWORD *)&(a) == *(DWORD *)&(b))

// Address: 0x001509D0
// Status: matching
// The alpha is left out.
static BOOL IsSameColour(D3DCOLORVALUE * a, D3DCOLORVALUE * b) {
	return SAME_BITS(a->r, b->r) && SAME_BITS(a->g, b->g) && SAME_BITS(a->b, b->b);
}

// Address: 0x001509F0
// Status: matching
// Without eSTOREMATERIAL_FIND in flags the ambient and the emissive colour and the power may differ.
static BOOL IsSameMaterial(D3DMATERIAL8 * a, D3DMATERIAL8 * b, UINT flags) {
	if (SAME_BITS(a->Diffuse.r, b->Diffuse.r) && SAME_BITS(a->Diffuse.g, b->Diffuse.g) &&
	    SAME_BITS(a->Diffuse.b, b->Diffuse.b) && SAME_BITS(a->Diffuse.a, b->Diffuse.a) &&
	    SAME_BITS(a->Specular.r, b->Specular.r) && SAME_BITS(a->Specular.g, b->Specular.g) &&
	    SAME_BITS(a->Specular.b, b->Specular.b)) {
		if (!(flags & eSTOREMATERIAL_FIND)) {
			return TRUE;
		}
		if (SAME_BITS(a->Ambient.r, b->Ambient.r) && SAME_BITS(a->Ambient.g, b->Ambient.g) &&
		    SAME_BITS(a->Ambient.b, b->Ambient.b) && IsSameColour(&a->Emissive, &b->Emissive) && a->Power == b->Power) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00150A70
// Status: matching
// Puts a material into a slot, makes it the one in use and returns its index. flags are eSTOREMATERIAL_*; index is
// the slot when none is looked for or found.
UINT __stdcall CMGameGL::StoreMaterial(UINT index, void * data, UINT flags) {
	D3DMATERIAL8 material;
	UINT i;
	if (index < g_materialSlotCount) {
		if (flags & eSTOREMATERIAL_D3DMATERIAL) {
			material = *(D3DMATERIAL8 *)data;
		} else {
			PackedMaterial * packed = (PackedMaterial *)data;
			UnpackColour((D3DVECTOR4 *)&material.Diffuse, packed->diffuse);
			UnpackColourRGB((D3DVECTOR *)&material.Ambient, packed->ambient);
			UnpackColourRGB((D3DVECTOR *)&material.Specular, packed->specular);
			UnpackColourRGB((D3DVECTOR *)&material.Emissive, packed->emissive);
			material.Power = packed->power;
		}
		if (flags & (eSTOREMATERIAL_FIND | eSTOREMATERIAL_FINDCOLOURS)) {
			for (i = 0; i < g_materialSlotCount; i++) {
				if (g_materialSlots[i].inUse != 0 && IsSameMaterial(&material, &g_materialSlots[i].material, flags)) {
					this->setMaterial(i);
					return i;
				}
			}
			for (i = 0; i < g_materialSlotCount; i++) {
				if (g_materialSlots[i].inUse == 0) {
					index = i;
					break;
				}
			}
		}
		g_materialSlots[index].material = material;
		g_materialSlots[index].inUse = 1;
		this->setMaterial(index);
		return index;
	}
	return E_INVALIDARG;
}

// Address: 0x00150BB0
// Status: matching
HRESULT CMGameGL::FreeMaterial(UINT index) {
	if (index < g_materialSlotCount) {
		g_materialSlots[index].material = g_defaultMaterial;
		g_materialSlots[index].inUse = 0;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00150C00
// Status: matching
// -1 frees all.
HRESULT __stdcall CMGameGL::FreeMaterials(int index) {
	if (index == -1) {
		for (UINT i = 0; i < g_materialSlotCount; i++) {
			if (i < g_materialSlotCount) {
				g_materialSlots[i].material = g_defaultMaterial;
				g_materialSlots[i].inUse = 0;
			}
		}
		return 0;
	}
	return FreeMaterial(index);
}

// Address: 0x00150C70
// Status: matching
int __stdcall CMGameGL::setMaterial(UINT index) {
	g_material = &g_materialSlots[index].material;
	D3DDevice_SetMaterial(&g_materialSlots[index].material);
	return 0;
}

// Address: 0x00150CA0
// Status: matching
// what is an eMATERIALPART; data is the value, or for the two whole materials the address.
HRESULT __stdcall CMGameGL::SetMaterialPart(int index, UINT what, UINT data) {
	MaterialSlot * slot = &g_materialSlots[index];
	switch (what) {
	case eMATERIALPART_DIFFUSE:
		UnpackColour((D3DVECTOR4 *)&slot->material.Diffuse, data);
		return 0;
	case eMATERIALPART_SPECULAR:
		UnpackColourRGB((D3DVECTOR *)&slot->material.Specular, data);
		return 0;
	case eMATERIALPART_AMBIENT:
		UnpackColourRGB((D3DVECTOR *)&slot->material.Ambient, data);
		return 0;
	case eMATERIALPART_EMISSIVE:
		UnpackColourRGB((D3DVECTOR *)&slot->material.Emissive, data);
		return 0;
	case eMATERIALPART_POWER:
		slot->material.Power = *(float *)&data;
		return 0;
	case eMATERIALPART_PACKED: {
		PackedMaterial * packed = (PackedMaterial *)data;
		UnpackColour((D3DVECTOR4 *)&slot->material.Diffuse, packed->diffuse);
		UnpackColourRGB((D3DVECTOR *)&slot->material.Ambient, packed->ambient);
		UnpackColourRGB((D3DVECTOR *)&slot->material.Specular, packed->specular);
		UnpackColourRGB((D3DVECTOR *)&slot->material.Emissive, packed->emissive);
		slot->material.Power = packed->power;
		return 0;
	}
	case eMATERIALPART_D3DMATERIAL:
		slot->material = *(D3DMATERIAL8 *)data;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00150D90
// Status: matching
// what as in SetMaterialPart
HRESULT __stdcall CMGameGL::GetMaterialPart(int index, UINT what, DWORD * out) {
	D3DMATERIAL8 * m = &g_materialSlots[index].material;
	switch (what) {
	case eMATERIALPART_AMBIENT:
		*out = this->PackColourRGB((D3DVECTOR *)&m->Ambient);
		return 0;
	case eMATERIALPART_SPECULAR:
		*out = this->PackColourRGB((D3DVECTOR *)&m->Specular);
		return 0;
	case eMATERIALPART_DIFFUSE:
		*out = this->PackColour((D3DVECTOR4 *)&m->Diffuse);
		return 0;
	case eMATERIALPART_EMISSIVE:
		*out = this->PackColourRGB((D3DVECTOR *)&m->Emissive);
		return 0;
	case eMATERIALPART_D3DMATERIAL:
		memcpy(out, m, sizeof(D3DMATERIAL8));
		return 0;
	case eMATERIALPART_PACKED:
		out[0] = this->PackColour((D3DVECTOR4 *)&m->Diffuse);
		out[1] = this->PackColourRGB((D3DVECTOR *)&m->Specular);
		out[2] = this->PackColourRGB((D3DVECTOR *)&m->Ambient);
		out[3] = this->PackColourRGB((D3DVECTOR *)&m->Emissive);
		out[4] = *(DWORD *)&m->Power;
		return 0;
	case eMATERIALPART_POWER:
		*out = *(DWORD *)&m->Power;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00150EA0
// Status: matching
// Symbol: ?AllocZeroedMemory@@YAPAXI@Z

// Address: 0x00150EE0
// Status: matching
HRESULT CMGameGL::AllocMaterials(MGLCLASS * params) {
	HRESULT hr;
	UINT count = params->materialCount;
	if (count != 0) {
		UINT size = count * sizeof(MaterialSlot);
		MaterialSlot * table = (MaterialSlot *)AllocZeroedMemory(size);
		if (table != 0) {
			g_materialSlots = table;
			g_materialSlotCount = params->materialCount;
			this->FreeMaterials(-1);
			hr = 0;
		} else {
			hr = E_OUTOFMEMORY;
		}
	} else {
		g_materialSlots = 0;
		g_materialSlotCount = 0;
		hr = 1;
	}
	return hr;
}

// Address: 0x00150F70
// Status: matching
void CMGameGL::FreeMaterialSlots() {
	if (g_materialSlots != 0) {
		FreeMemory(g_materialSlots);
		g_materialSlots = 0;
		g_materialSlotCount = 0;
	}
}
