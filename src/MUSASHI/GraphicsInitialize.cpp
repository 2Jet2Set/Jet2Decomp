/* JSRF Decompilation: MUSASHI/GraphicsInitialize.cpp
CMGameGL's transforms, its texture arrays, its counters, the resources that the caller hands over, its properties, and how
the device is initialized and released; the interface ids of the graphics classes.
*/
#include "fold_GraphicsInitialize.h"
#include "GraphicsInitialize.hpp"

static DWORD g_prevPerfCount = 0;
static UINT g_twoSecondFrameTimer = 0;

// Address: 0x00154360
// Status: matching
void CMGameGL::GetTransposedCurrentMatrix(float * out) {
	out[0] = (*this->m_lplpMMatrixCurrentMatrix)[0];
	out[1] = (*this->m_lplpMMatrixCurrentMatrix)[1];
	out[2] = (*this->m_lplpMMatrixCurrentMatrix)[2];
	out[3] = (*this->m_lplpMMatrixCurrentMatrix)[3];
	out[4] = (*this->m_lplpMMatrixCurrentMatrix)[4];
	out[5] = (*this->m_lplpMMatrixCurrentMatrix)[5];
	out[6] = (*this->m_lplpMMatrixCurrentMatrix)[6];
	out[7] = (*this->m_lplpMMatrixCurrentMatrix)[7];
	out[8] = (*this->m_lplpMMatrixCurrentMatrix)[8];
	out[9] = (*this->m_lplpMMatrixCurrentMatrix)[9];
	out[10] = (*this->m_lplpMMatrixCurrentMatrix)[10];
	out[11] = (*this->m_lplpMMatrixCurrentMatrix)[11];
	out[12] = (*this->m_lplpMMatrixCurrentMatrix)[12];
	out[13] = (*this->m_lplpMMatrixCurrentMatrix)[13];
	out[14] = (*this->m_lplpMMatrixCurrentMatrix)[14];
	out[15] = (*this->m_lplpMMatrixCurrentMatrix)[15];
	transpose((D3DMATRIX *)out);
}

// Address: 0x00154420
// Status: matching
UINT __stdcall CMGameGL::setTransform(UINT type, D3DMATRIX * matrix) {
	if (matrix == (D3DMATRIX *)-1) {
		D3DDevice_SetTransform((D3DTRANSFORMSTATETYPE)type, (D3DMATRIX *)*this->m_lplpMMatrixCurrentMatrix);
		return 0;
	}
	if (matrix != NULL) {
		if (type != 1) {
			D3DDevice_SetTransform((D3DTRANSFORMSTATETYPE)type, matrix);
			return 0;
		}
		g_projectionMatrix._11 = matrix->_11;
		g_projectionMatrix._12 = matrix->_12;
		g_projectionMatrix._13 = matrix->_13;
		g_projectionMatrix._14 = matrix->_14;
		g_projectionMatrix._21 = matrix->_21;
		g_projectionMatrix._22 = matrix->_22;
		g_projectionMatrix._23 = matrix->_23;
		g_projectionMatrix._24 = matrix->_24;
		g_projectionMatrix._31 = matrix->_31;
		g_projectionMatrix._32 = matrix->_32;
		g_projectionMatrix._33 = matrix->_33;
		g_projectionMatrix._34 = matrix->_34;
		g_projectionMatrix._41 = matrix->_41;
		g_projectionMatrix._42 = matrix->_42;
		g_projectionMatrix._43 = matrix->_43;
		g_projectionMatrix._44 = matrix->_44;
		D3DDevice_SetTransform(D3DTS_PROJECTION, matrix);
		return 0;
	}
	D3DDevice_SetTransform((D3DTRANSFORMSTATETYPE)type, &g_identityMatrix);
	return 0;
}


// Address: 0x00154520
// Status: matching
UINT __stdcall CMGameGL::setWorldTransform(UINT index, D3DMATRIX * matrix) {
	return this->setTransform(index + 6, matrix);
}

// Address: 0x00154540
// Status: matching
UINT __stdcall CMGameGL::setTextureTransform(UINT index, D3DMATRIX * matrix) {
	return this->setTransform(index + 2, matrix);
}

// Address: 0x00154560
// Status: matching
// Lights a vertex as the device would: from two packed colours, or from the material when colours is NULL, with the
// directional light and the point lights in reach. out takes the diffuse and the specular colour.
HRESULT __stdcall CMGameGL::ComputeVertexLighting(DWORD * out, D3DVECTOR * position, D3DVECTOR * normal, DWORD * colours) {
	struct {
		D3DVECTOR4 diffuse;
		D3DVECTOR4 specular;
		D3DVECTOR4 ambient;
		D3DVECTOR4 direction;
		D3DVECTOR4 colour;
		D3DVECTOR4 work;
	} lighting;
	if (out != NULL && normal != NULL) {
		float alpha;
		TransformNormal((D3DVECTOR *)&lighting.direction, normal);
		vNormalized((D3DVECTOR *)&lighting.direction, (D3DVECTOR *)&lighting.direction);
		*(D3DVECTOR *)&lighting.ambient = *(D3DVECTOR *)&g_sceneLighting.ambient;
		elementMul((D3DVECTOR *)&lighting.ambient, (D3DVECTOR *)&lighting.ambient,
				(D3DVECTOR *)&g_sceneLighting.light.Ambient);
		float diffuseScale = fmax(-vDot((D3DVECTOR *)&lighting.direction, (D3DVECTOR *)&g_sceneLighting.direction), 0.0f);
		float specularScale = fmax(-vDot((D3DVECTOR *)&lighting.direction, (D3DVECTOR *)&g_sceneLighting.halfVector), 0.0f);
		vProd((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&g_sceneLighting.light.Diffuse, diffuseScale);
		if (colours != NULL) {
			vProd((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&g_sceneLighting.light.Specular, specularScale);
			UnpackColour(&lighting.colour, colours[0]);
			UnpackColourRGB((D3DVECTOR *)&lighting.work, colours[1]);
			alpha = lighting.colour.w;
			elementMul((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.colour);
			vSum((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.ambient);
			elementMul((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.work);
			vSum((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.ambient);
		} else {
			D3DMATERIAL8 * material = g_material;
			vProd((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&g_sceneLighting.light.Specular, FloatPow(specularScale,
					material->Power));
			alpha = material->Diffuse.a;
			elementMul((D3DVECTOR *)&lighting.ambient, (D3DVECTOR *)&lighting.ambient, (D3DVECTOR *)&material->Ambient);
			elementMul((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&material->Diffuse);
			vSum((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&material->Emissive);
			vSum((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&lighting.ambient);
			elementMul((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&material->Specular);
			vSum((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&material->Ambient);
		}
		if (g_pointLightList != NULL && position != NULL) {
			TransformVertex((D3DVECTOR *)&lighting.work, position);
			for (LightSlot ** slot = g_pointLightList; *slot != NULL; slot++) {
				D3DLIGHT8 * light = &(*slot)->light;
				vDiff((D3DVECTOR *)&lighting.colour, (D3DVECTOR *)&lighting.work, &light->Position);
				float distance = vNorm((D3DVECTOR *)&lighting.colour);
				if (distance < light->Range) {
					vNormalized((D3DVECTOR *)&lighting.colour, (D3DVECTOR *)&lighting.colour);
					float amount = fmax(-vDot((D3DVECTOR *)&lighting.direction, (D3DVECTOR *)&lighting.colour), 0.0f);
					amount = ReciprocalEstimate(distance * light->Attenuation2 * distance) * amount;
					vAddProd((D3DVECTOR *)&lighting.diffuse, (D3DVECTOR *)&light->Diffuse, amount);
					vAddProd((D3DVECTOR *)&lighting.specular, (D3DVECTOR *)&light->Specular, amount);
				}
			}
		}
		lighting.diffuse.x = FSat(lighting.diffuse.x, 0.0f, 1.0f);
		lighting.diffuse.y = FSat(lighting.diffuse.y, 0.0f, 1.0f);
		lighting.diffuse.z = FSat(lighting.diffuse.z, 0.0f, 1.0f);
		lighting.diffuse.w = alpha;

		lighting.specular.x = FSat(lighting.specular.x, 0.0f, 1.0f);
		lighting.specular.y = FSat(lighting.specular.y, 0.0f, 1.0f);
		lighting.specular.z = FSat(lighting.specular.z, 0.0f, 1.0f);
		out[0] = this->PackColour(&lighting.diffuse);
		out[1] = this->PackColourRGB((D3DVECTOR *)&lighting.specular);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x001548E0
// Status: matching
BOOL __stdcall CMGameGL::isTextureFormatSupported(UINT index) {
	return g_textureFormatSupported[index] != 0;
}

// Address: 0x00154900
// Status: matching
DWORD CMGameGL::FormatFromIndex(DWORD format, BOOL linear) {
	if (linear) {
		if (format < 16) return g_linearFormats[format];
	} else {
		if (format < 16) return g_memoryFormats[format];
	}
	return -1;
}

// Address: 0x00154930
// Status: matching
UINT CMGameGL::IndexFromFormat(DWORD format) {
	UINT i;
	for (i = 0; i < 16; i++) if (g_memoryFormats[i] == format) return i;
	for (i = 1; i < 16; i++) if (g_linearFormats[i] == format) return i;
	return -1;
}

// Address: 0x00154970
// Status: matching
BOOL CMGameGL::IsLinearFormat(DWORD format) {
	for (UINT i = 0; i < 16; i++) if (g_linearFormats[i] == format) return TRUE;
	return FALSE;
}

// Address: 0x001549A0
// Status: matching
// The array of the textures, the one of their depth buffers and a byte a slot are one block. It also notes for each of the
// sixteen formats whether the device takes it for a texture and for a volume texture.
HRESULT CMGameGL::AllocTextureArrays(MGLCLASS * params, DWORD format) {
	g_memoryFormats[0] = format;
	UINT size = params->textureSlots * (sizeof(D3DTexture *) + sizeof(D3DSurface *) + 1);
	D3DTexture ** allocation = (D3DTexture **)AllocZeroedMemory(size);
	if (allocation != NULL) {
		memset(g_textureFormatSupported, 0, sizeof g_textureFormatSupported);
		UINT i;
		for (i = 0; i < 16; i++) {
			if (Direct3D::CheckDeviceFormat(0, D3DDEVTYPE_HAL, (D3DFORMAT)format, 0, D3DRTYPE_TEXTURE,
					(D3DFORMAT)g_memoryFormats[i]) >= 0) {
				g_textureFormatSupported[i] = 0xFF;
			}
		}
		memset(g_volumeFormatSupported, 0, sizeof g_volumeFormatSupported);
		for (i = 0; i < 16; i++) {
			if (Direct3D::CheckDeviceFormat(0, D3DDEVTYPE_HAL, (D3DFORMAT)format, 0, D3DRTYPE_VOLUMETEXTURE,
					(D3DFORMAT)g_memoryFormats[i]) >= 0) {
				g_volumeFormatSupported[i] = 0xFF;
			}
		}
		g_textures = allocation;
		g_depthSurfaces = (D3DSurface **)(allocation + params->textureSlots);
		g_textureCount = params->textureSlots;
		memset(g_tiles, 0, sizeof(g_tiles));
		return 0;
	}
	g_textures = NULL;
	g_depthSurfaces = NULL;
	g_textureCount = 0;
	return E_OUTOFMEMORY;
}

// Address: 0x00154AE0
// Status: matching
void __fastcall unsetTexture(CMGameGL * self) {
	D3DDevice_SetTexture(0, NULL);
	D3DDevice_SetTexture(1, NULL);
	D3DDevice_SetTexture(2, NULL);
}

// Address: 0x00154B00
// Status: matching
BOOL CMGameGL::IsVolumeTexture(UINT index) {
	D3DTexture * texture = g_textures[index];
	UINT type = texture->GetType();
	return type == D3DRTYPE_VOLUMETEXTURE;
}

// Address: 0x00154B20
// Status: matching
void CMGameGL::FreeTextureArrays() {
	if (g_textures != NULL) {
		D3DDevice_SetTexture(0, NULL);
		D3DDevice_SetTexture(1, NULL);
		D3DDevice_SetTexture(2, NULL);
		this->FreeTextures(-1);
		FreeMemory(g_textures);
		g_textures = NULL;
		g_depthSurfaces = NULL;
		g_textureCount = 0;
		memset(g_textureFormatSupported, 0, sizeof g_textureFormatSupported);
		memset(g_tiles, 0, sizeof(g_tiles));
	}
}

// Address: 0x00154BB0
// Status: matching
void __stdcall CMGameGL::WaitForVBlank(UINT mode) {
	D3DRASTER_STATUS status;
	if (mode != eVBLANK_NEXTPICTURE) {
		do { D3DDevice_GetRasterStatus(&status); } while ((UINT)status.InVBlank == mode);
		return;
	}
	do { D3DDevice_GetRasterStatus(&status); } while (!status.InVBlank);
	do { D3DDevice_GetRasterStatus(&status); } while (status.ScanLine == 0);
}

// Address: 0x00154C10
// Status: matching
// Assembly like tint: it rounds, where a cast would cut off.
__declspec(naked) int ROUND(float value) {
	__asm {
		cvtss2si eax, dword ptr [esp + 4]
		ret
	}
}

// Address: 0x00154C20
// Status: matching
void CMGameGL::resetPerfCounters() {
	this->perfCounters.frameTriangleCnt = 0;
	this->perfCounters.drawCallCount = 0;
	this->perfCounters.unused_0x10 = 0;
	this->perfCounters.unused_0x14 = 0;
}

// Address: 0x00154C30
// Status: matching
// Every 120 frames.
void CMGameGL::calculatePerformance() {
	this->cumulativeTriangleCount = this->perfCounters.frameTriangleCnt + this->cumulativeTriangleCount;
	if (g_twoSecondFrameTimer++ == 120) {
		LARGE_INTEGER counter;
		QueryPerformanceCounter(&counter);
		float rate = this->perfFreq / (float)(counter.u.LowPart - g_prevPerfCount);
		this->perfCounters.fps = ROUND((float)g_twoSecondFrameTimer * rate);
		this->perfCounters.trianglesPerSecond = ROUND((float)this->cumulativeTriangleCount * rate);
		this->cumulativeTriangleCount = 0;
		g_prevPerfCount = counter.u.LowPart;
		g_twoSecondFrameTimer = 0;
	}
}

// Address: 0x00154CF0
// Status: matching
UINT __stdcall CMGameGL::getPerfCounters(SGraphicsPerformanceCounters * out) {
	if (out != NULL) {
		out->fps = this->perfCounters.fps;
		out->trianglesPerSecond = this->perfCounters.trianglesPerSecond;
		out->frameTriangleCnt = this->perfCounters.frameTriangleCnt;
		out->drawCallCount = this->perfCounters.drawCallCount;
		out->unused_0x10 = 0;
		out->unused_0x14 = 0;
		return 1;
	}
	return E_INVALIDARG;
}

// Address: 0x00154D30
// Status: matching
HRESULT CMGameGL::StoreParams(MGLCLASS * params) {
	this->window = params->window;
	this->viewportWidth = params->width;
	SetRect(&this->viewportCorners, 0, 0, this->viewportWidth, this->viewportHeight = params->height);
	memcpy(&this->savedParams, params, sizeof(*params));
	return 0;
}

// Address: 0x00154D70
// Status: matching
HRESULT __stdcall CMGameGL::ImportLibrary(UINT which, void * library) {
	switch (which) {
	case eLIBRARY_MATH: return MMath_ImportLibrary((SMMathExport *)library);
	case eLIBRARY_MATRIX: {
		HRESULT result = MMatrix_ImportLibrary((SMMatrixExport *)library);
		if (result >= 0) {
			this->m_lplpMMatrixCurrentMatrix = ((SMMatrixExport *)library)->m_lplpCurrentMatrix;
			this->UpdateViewVolume();
		}
		return result;
	}
	default: return E_INVALIDARG;
	}
}

// Address: 0x00154DC0
// Status: matching
void * __stdcall CMGameGL::ExportLibrary(UINT which) {
	switch (which) {
	case eLIBRARY_GRAPHICS: this->AddRef(); return this;
	case eLIBRARY_MATH: return MMath_ExportLibrary();
	case eLIBRARY_MATRIX: return MMatrix_ExportLibrary();
	default: return NULL;
	}
}

// Address: 0x00154E00
// Status: matching
HRESULT CMGameGL::InitializeLibraries(MGLCLASS * params) {
	if (params->m_MMath == NULL || params->m_MMatrix == NULL) return E_INVALIDARG;
	HRESULT result = this->ImportLibrary(eLIBRARY_MATH, params->m_MMath);
	if (result >= 0) return this->ImportLibrary(eLIBRARY_MATRIX, params->m_MMatrix);
	return result;
}

// Address: 0x00154E40
// Status: matching
HRESULT CMGameGL::AllocResourceTable(MGLCLASS * params) {
	void ** allocation = (void **)GlobalAlloc(GPTR, 512 * sizeof(void *));
	if (allocation != NULL) {
		g_resources = allocation;
		g_resourceCount = 512;
		return 0;
	}
	return E_OUTOFMEMORY;
}

// Address: 0x00154E70
// Status: matching
void CMGameGL::ReleaseResources() {
	if (g_resourceCount != 0) {
		for (UINT i = 0; i < g_resourceCount; i++) {
			if (g_resources[i] != NULL) {
				do {
					IUnknown * resource = (IUnknown *)g_resources[i];
					if (resource->Release() == 0) break;
				} while (true);
				g_resources[i] = NULL;
			}
		}
		if (g_resources != NULL) {
			GlobalFree(g_resources);
			g_resources = NULL;
			g_resourceCount = 0;
		}
	}
}

// Address: 0x00154EE0
// Status: matching
HRESULT CMGameGL::AddResource(void * object) {
	if (g_resourceCount != 0) {
	void ** allocation;
	do {
		for (UINT i = 0; i < g_resourceCount; i++) {
			if (g_resources[i] == NULL) {
				g_resources[i] = object;
				return 0;
			}
		}
		allocation = (void **)GlobalAlloc(GPTR, (g_resourceCount + 512) * sizeof(void *));
  // An original defect: allocation is looked at only behind the loop.
		memcpy(allocation, g_resources, g_resourceCount * sizeof(void *));
		GlobalFree(g_resources);
		g_resources = allocation;
		g_resourceCount += 512;
	} while (allocation != NULL);
	return E_OUTOFMEMORY;
	}
	return 1;
}

// Address: 0x00154F80
// Status: matching
HRESULT CMGameGL::RemoveResource(void * object) {
	if (g_resourceCount != 0) {
	for (UINT i = 0; i < g_resourceCount; i++) {
		if (g_resources[i] == object) {
			g_resources[i] = NULL;
			return 0;
		}
	}
	return E_NOINTERFACE;
	}
	return 1;
}

// Address: 0x00154FD0
// Status: matching
HRESULT CMGameGL::ReleaseDevice() {
	RestoreGammaRamp();
	this->ClearVertexShaderHandle();
	this->ClearLight();
	this->ClearDefaultViewport();
	this->ClearDefaultState();
	this->ReleaseResources();
	this->FreeMaterialSlots();
	this->FreeTextureArrays();
	if (g_direct3D != NULL) {
		if (g_device != NULL) {
			while (D3DDevice_Release() != 0) {}
			g_device = NULL;
		}
		if (g_recreating == 0) g_direct3D = NULL;
	}
	return 0;
}

// Address: 0x00155050
// Status: matching
HRESULT __stdcall CMGameGL::SetDisplayMode(MGLCLASS * params, BOOL recreate) {
	if (params != NULL) {
	MGLCLASS state = this->savedParams;
	state.width = params->width;
	state.height = params->height;
	state.colorBits = params->colorBits;
	state.backBufferCount = params->backBufferCount;
	state.multiSampleType = params->multiSampleType;
	if (recreate) {
		g_recreating = 1;
		this->ReleaseDevice();
		HRESULT result = this->Initialize(&state);
		g_recreating = 0;
		return result;
	}
	this->StoreParams(&state);
	HRESULT result = E_FAIL;
	this->backBufferFormat = this->FindDisplayFormat(&state);
	if (this->backBufferFormat != (DWORD)-1) {
		this->depthStencilFormat = this->FindDepthFormat(&state, this->backBufferFormat, &this->includeStencilForClearing);
		if (this->depthStencilFormat != (DWORD)-1) {
			result = this->CreateOrResetDevice(&state, FALSE);
			if (result >= 0) this->SetDefaultViewport(&state);
		}
	}
	return result;
	}
	return E_INVALIDARG;
}

// Address: 0x00155150
// Status: matching
// type is an ePROPERTY. The objects are the result, the texture is that of the slot outOrIndex; the rest goes to outOrIndex
// or is the result.
DWORD __stdcall CMGameGL::GetProperty(UINT type, void * outOrIndex) {
	D3DSurface * surface = NULL;
	D3DVECTOR4 doubled;
	switch (type) {
	case ePROPERTY_DIRECT3D: return (DWORD)g_direct3D;
	case ePROPERTY_DEVICE: D3DDevice_AddRef(); return (DWORD)g_device;
	case ePROPERTY_BACKBUFFER:
		D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &surface);
		if (surface->AddRef() >= 2) surface->Release();
		return (DWORD)surface;
	case ePROPERTY_DEPTHBUFFER:
		if (D3DDevice_GetDepthStencilSurface(&surface) < 0) break;
		if (surface->AddRef() >= 2) surface->Release();
		return (DWORD)surface;
	case ePROPERTY_TEXTURE:
		if ((UINT)outOrIndex < g_textureCount) {
			D3DTexture * texture = g_textures[(UINT)outOrIndex];
			texture->AddRef();
			return (DWORD)texture;
		}
		break;
	case ePROPERTY_LIGHT:
		if (outOrIndex != NULL) *(D3DLIGHT8 *)outOrIndex = g_sceneLighting.light;
		return (DWORD)&g_sceneLighting.light;
	case ePROPERTY_MATERIAL:
		if (outOrIndex != NULL) *(D3DMATERIAL8 *)outOrIndex = *g_material;
		return (DWORD)g_material;
	case ePROPERTY_LIGHTDIRECTION:
		if (outOrIndex != NULL) *(D3DVECTOR *)outOrIndex = *(D3DVECTOR *)&g_sceneLighting.direction;
		return (DWORD)&g_sceneLighting.direction;
	case ePROPERTY_HALFVECTOR:
		if (outOrIndex != NULL) *(D3DVECTOR *)outOrIndex = *(D3DVECTOR *)&g_sceneLighting.halfVector;
		return (DWORD)&g_sceneLighting.halfVector;
	case ePROPERTY_LIGHTCOLOUR: return this->PackColourRGB((D3DVECTOR *)&g_sceneLighting.diffuse);
	case ePROPERTY_AMBIENT:
		vProd((D3DVECTOR *)&doubled, (D3DVECTOR *)&g_sceneLighting.ambient, 2.0f);
		return this->PackColourRGB((D3DVECTOR *)&doubled);
	case ePROPERTY_NEARZ: *(float *)outOrIndex = this->nearZ; break;
	case ePROPERTY_FARZ: *(float *)outOrIndex = this->farZ; break;
	case ePROPERTY_FOCALLENGTH: *(float *)outOrIndex = this->focalLength; break;
	case ePROPERTY_FIELDOFVIEW: return this->fieldOfView;
	}
	return 0;
}

// Address: 0x00155380
// Status: matching
HRESULT __stdcall CMGameGL::Initialize(MGLCLASS * params) {
	if (g_direct3D == NULL || g_recreating != 0) {
		if (params != NULL) {
			this->window = params->window;
			this->viewportWidth = params->width;
			SetRect(&this->viewportCorners, 0, 0, this->viewportWidth, this->viewportHeight = params->height);
			DWORD recreating = g_recreating;
			memcpy(&this->savedParams, params, sizeof(*params));
			HRESULT hr = E_FAIL;
			if (recreating == 0) {
				hr = this->InitializeLibraries(params);
				if (hr >= 0) {
					g_direct3D = Direct3DCreate8(0);
					hr = E_FAIL;
					g_gameGL = this;
					this->backBufferFormat = this->FindDisplayFormat(params);
					if (this->backBufferFormat != (DWORD)-1) {
						this->depthStencilFormat = this->FindDepthFormat(params, this->backBufferFormat,
								&this->includeStencilForClearing);
						if (this->depthStencilFormat != (DWORD)-1) {
							hr = this->AllocTextureArrays(params, this->backBufferFormat);
							if (hr >= 0) {
								hr = this->AllocMaterials(params);
								if (hr >= 0) {
									hr = this->CreateOrResetDevice(params, TRUE);
									if (hr >= 0) {
										hr = this->AllocResourceTable(params);
										if (hr >= 0) {
											hr = this->SetDefaultState(params);
											if (hr >= 0) {
												this->SetDefaultViewport(params);
												this->ResetLighting(params);
												this->ResetSelectedShader(params);
												this->SaveGammaRamp(params);
												this->resetPerfCounters();
												return S_OK;
											}
										}
									}
								}
							}
						}
					}
				}
			}
			g_recreating = 0;
			this->ReleaseDevice();
			return hr;
		}
		return E_INVALIDARG;
	}
	return CO_E_ALREADYINITIALIZED;
}

// Address: 0x001E1340
extern const IID IID_CMGameGLFont = { 0xD29BA4AD, 0xB51F, 0x4695, { 0x84, 0x8B, 0x63, 0xF1, 0x5C, 0x70, 0xB4, 0xD5 } };
// Address: 0x001E1350
extern const IID IID_CGammaRamp = { 0x848D7AA9, 0x5907, 0x40AF, { 0xBD, 0x75, 0x08, 0xD2, 0xEF, 0x7F, 0xC3, 0x06 } };
// Address: 0x001E1360
extern const IID IID_CBackBuffer = { 0xC985D55F, 0xD673, 0x4D56, { 0xBF, 0x80, 0x19, 0xD1, 0xEE, 0x1A, 0x1A, 0x45 } };
// Address: 0x001E1370
extern const IID IID_CTextureSurface = { 0x041A7126, 0x9430, 0x446C, { 0x9F, 0x0D, 0xE5, 0xD3, 0xF8, 0xB6, 0x8E, 0x90 } };
// Address: 0x001E1380
extern const IID IID_CImageSurface = { 0x8476B96F, 0xF51D, 0x46E8, { 0xB7, 0x48, 0x7C, 0x1A, 0xBF, 0x53, 0x0A, 0x26 } };
// Address: 0x001E1390
extern const IID IID_CPixelShader = { 0x121DBBE1, 0x67A9, 0x486D, { 0xB3, 0x10, 0x26, 0x79, 0x77, 0x92, 0x3B, 0x75 } };
// Address: 0x001E13A0
extern const IID IID_CVertexShader = { 0x1752DAAE, 0xB33C, 0x4428, { 0xB5, 0x9A, 0x8A, 0x74, 0x05, 0xD9, 0xB1, 0x83 } };
// Address: 0x001E13B0
extern const IID IID_CWrappedBuffer = { 0x825F2A5F, 0x71EF, 0x4076, { 0xBD, 0xCD, 0x5F, 0x9B, 0xB3, 0xFD, 0x79, 0x17 } };
// Address: 0x001E13C0
extern const IID IID_CVertexBuffer = { 0xB32F5B75, 0x5812, 0x469D, { 0xA6, 0xC9, 0x63, 0x7C, 0xCB, 0x22, 0x25, 0x74 } };
// Address: 0x001E13D0
extern const IID IID_CDeviceLights = { 0xA1A51E3F, 0x533D, 0x48C7, { 0x9C, 0xD0, 0xC5, 0xF5, 0xF8, 0xF1, 0x2D, 0x81 } };
// Address: 0x001E13E0
extern const IID IID_CMGameGL = { 0x658fa560, 0x6e06, 0x4ed9, { 0xa5, 0xfc, 0xd5, 0xe4, 0x55, 0x9a, 0x6b, 0x4a } };

// Address: 0x0022E700
__declspec(align(32)) D3DMATRIX g_identityMatrix = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};

// Address: 0x0022E740
DWORD g_memoryFormats[16] = {
	D3DFMT_UNKNOWN, D3DFMT_X1R5G5B5, D3DFMT_R5G6B5, D3DFMT_A1R5G5B5, D3DFMT_A4R4G4B4, D3DFMT_X8R8G8B8,
	D3DFMT_A8R8G8B8, D3DFMT_DXT1, D3DFMT_DXT2, D3DFMT_DXT3, D3DFMT_DXT4, D3DFMT_DXT5, D3DFMT_V8U8, D3DFMT_L6V5U5,
			D3DFMT_VERTEXDATA, D3DFMT_L8
};

// Address: 0x0022E780
DWORD g_linearFormats[16] = {
	D3DFMT_UNKNOWN, D3DFMT_LIN_X1R5G5B5, D3DFMT_LIN_R5G6B5, D3DFMT_LIN_A1R5G5B5, D3DFMT_LIN_A4R4G4B4, D3DFMT_LIN_X8R8G8B8,
	D3DFMT_LIN_A8R8G8B8, D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA,
	D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA, D3DFMT_VERTEXDATA, D3DFMT_LIN_L8
};

extern BYTE g_volumeFormatSupported[22];

// Address: 0x00265000
D3DCAPS8 g_caps = { (D3DDEVTYPE)0 };

// Address: 0x002650D4
IDirect3DDevice8 * g_device = NULL;

// Address: 0x002650D8
CMGameGL * g_gameGL = 0;

// Address: 0x002650DC
IDirect3D8 * g_direct3D = NULL;

// Address: 0x002650E0
DWORD g_recreating = 0;

// Address: 0x002650E4
void ** g_resources = 0;

// Address: 0x002650E8
UINT g_resourceCount = 0;

