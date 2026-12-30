/* JSRF Decompilation: MUSASHI/CVertexShader.cpp
The vertex shader and its constants, and the function of CMGameGL that makes it.
*/

#include "MGameGL.hpp"

// The transform times the projection, as four constants
// Address: 0x00264C20
float g_shaderProduct[16] = { 0 };
// The constants that SetShaderConstant puts together
// Address: 0x00264C60
__declspec(align(32)) float g_shaderConstants[16] = { 0 };

// Address: 0x0014D9B0
// Status: matching
DWORD CMGameGL::ResetSelectedShader(MGLCLASS * params) {
	g_selectedShader = 0;
	return 0;
}

// Address: 0x0014D9C0
// Status: matching
void CMGameGL::ClearVertexShaderHandle() {
	g_selectedShader = 0;
}

// Address: 0x0014D9D0
// Status: matching
HRESULT __stdcall CMGameGL::setShaderConstantMode(DWORD mode) {
	if (mode != 1) {
		D3DDevice_SetShaderConstantMode(0);
		return 0;
	}
	D3DDevice_SetShaderConstantMode(1);
	return 0;
}

// Address: 0x0014D9F0
// Status: matching
HRESULT __stdcall CVertexShader::SelectShader() {
	g_gameGL->vertexStride = this->vertexSize;
	g_selectedShader = this->sub.handle;
	g_currentShader = this->sub.handle;
	D3DDevice_SetVertexShader(this->sub.handle);
	return 0;
}

// Address: 0x0014DA20
// Status: matching
void __stdcall CVertexShader::ClearShaderHandle() {
	g_selectedShader = 0;
}

// Address: 0x0014DA30
// Status: matching
// The transform b times the projection a, transposed as the constants want it
float * __fastcall MultiplyForShader(float * a, float * b) {
__asm {
	mov eax, offset g_shaderProduct
	prefetchnta [eax]
	prefetchnta [eax + 0x20]
	movss xmm0, [edx]
	movss xmm1, [edx + 4]
	movss xmm2, [edx + 8]
	movss xmm3, xmm2
	mulss xmm0, [ecx]
	mulss xmm1, [ecx + 0x14]
	mulss xmm2, [ecx + 0x28]
	mulss xmm3, [ecx + 0x2c]
	movss [eax], xmm0
	movss [eax + 0x10], xmm1
	movss [eax + 0x20], xmm2
	movss [eax + 0x30], xmm3
	movss xmm0, [edx + 0x10]
	movss xmm1, [edx + 0x14]
	movss xmm2, [edx + 0x18]
	movss xmm3, xmm2
	mulss xmm0, [ecx]
	mulss xmm1, [ecx + 0x14]
	mulss xmm2, [ecx + 0x28]
	mulss xmm3, [ecx + 0x2c]
	movss [eax + 4], xmm0
	movss [eax + 0x14], xmm1
	movss [eax + 0x24], xmm2
	movss [eax + 0x34], xmm3
	movss xmm0, [edx + 0x20]
	movss xmm1, [edx + 0x24]
	movss xmm2, [edx + 0x28]
	movss xmm3, xmm2
	mulss xmm0, [ecx]
	mulss xmm1, [ecx + 0x14]
	mulss xmm2, [ecx + 0x28]
	mulss xmm3, [ecx + 0x2c]
	movss [eax + 8], xmm0
	movss [eax + 0x18], xmm1
	movss [eax + 0x28], xmm2
	movss [eax + 0x38], xmm3
	movss xmm0, [edx + 0x30]
	movss xmm1, [edx + 0x34]
	movss xmm2, [edx + 0x38]
	movss xmm3, xmm2
	mulss xmm0, [ecx]
	mulss xmm1, [ecx + 0x14]
	mulss xmm2, [ecx + 0x28]
	mulss xmm3, [ecx + 0x2c]
	addss xmm0, [ecx + 0x30]
	addss xmm1, [ecx + 0x34]
	addss xmm2, [ecx + 0x38]
	movss [eax + 0xc], xmm0
	movss [eax + 0x1c], xmm1
	movss [eax + 0x2c], xmm2
	movss [eax + 0x3c], xmm3
}
}

// Address: 0x0014DB40
// Status: matching
// The normal v in the space of m
static void TransformDirection(D3DVECTOR * out, D3DVECTOR * v, float * m) {
	out->x = vDot((D3DVECTOR *)m, v);
	out->y = vDot((D3DVECTOR *)(m + 4), v);
	out->z = vDot((D3DVECTOR *)(m + 8), v);
	vNormalized(out, out);
}

// Address: 0x0014DB70
// Status: matching
// With data, mode is the number of constants, without it an eSHADERCONSTANT.
HRESULT __stdcall CVertexShader::SetShaderConstant(INT Register, const void * pConstantData, DWORD mode) {
	if (pConstantData == NULL) {
		if (mode & 0xF) {
			switch (mode) {
			case eSHADERCONSTANT_TRANSFORMPROJECTION:
				g_gameGL->getTransform(D3DTS_PROJECTION, (D3DMATRIX *)g_shaderConstants, 0);
				D3DDevice_SetVertexShaderConstant(Register, MultiplyForShader(g_shaderConstants,
						*g_gameGL->m_lplpMMatrixCurrentMatrix), 4);
				return 0;
			case eSHADERCONSTANT_TRANSFORM:
				g_gameGL->GetTransposedCurrentMatrix(g_shaderConstants);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			case eSHADERCONSTANT_PROJECTION:
				g_gameGL->getTransform(D3DTS_PROJECTION, (D3DMATRIX *)g_shaderConstants, 1);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			case eSHADERCONSTANT_WORLD:
				g_gameGL->getTransform(D3DTS_WORLD, (D3DMATRIX *)g_shaderConstants, 1);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			case eSHADERCONSTANT_WORLD1:
				g_gameGL->getTransform(D3DTS_WORLD1, (D3DMATRIX *)g_shaderConstants, 1);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			case eSHADERCONSTANT_WORLD2:
				g_gameGL->getTransform(D3DTS_WORLD2, (D3DMATRIX *)g_shaderConstants, 1);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			case eSHADERCONSTANT_WORLD3:
				g_gameGL->getTransform(D3DTS_WORLD3, (D3DMATRIX *)g_shaderConstants, 1);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			}
			return E_INVALIDARG;
		} else if (mode & 0xF0) {
			D3DVECTOR * light;
			switch (mode) {
			case eSHADERCONSTANT_MODELLIGHTING:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.diffuse, 1);
				D3DDevice_SetVertexShaderConstant(Register + 1, &g_sceneLighting.ambient, 1);
				TransformDirection((D3DVECTOR *)g_shaderConstants, (D3DVECTOR *)&g_sceneLighting.direction,
						*g_gameGL->m_lplpMMatrixCurrentMatrix);
				D3DDevice_SetVertexShaderConstant(Register + 2, g_shaderConstants, 1);
				TransformDirection((D3DVECTOR *)g_shaderConstants, (D3DVECTOR *)&g_sceneLighting.halfVector,
						*g_gameGL->m_lplpMMatrixCurrentMatrix);
				D3DDevice_SetVertexShaderConstant(Register + 3, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_MODELLIGHTDIRECTION:
				light = (D3DVECTOR *)&g_sceneLighting.direction;
				break;
			case eSHADERCONSTANT_MODELHALFVECTOR:
				light = (D3DVECTOR *)&g_sceneLighting.halfVector;
				break;
			case eSHADERCONSTANT_LIGHTCOLOUR:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.diffuse, 1);
				return 0;
			case eSHADERCONSTANT_AMBIENT:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.ambient, 1);
				return 0;
			case eSHADERCONSTANT_LIGHTDIRECTION:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.direction, 1);
				return 0;
			case eSHADERCONSTANT_HALFVECTOR:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.halfVector, 1);
				return 0;
			case eSHADERCONSTANT_LIGHTING:
				D3DDevice_SetVertexShaderConstant(Register, &g_sceneLighting.diffuse, 1);
				D3DDevice_SetVertexShaderConstant(Register + 1, &g_sceneLighting.ambient, 1);
				D3DDevice_SetVertexShaderConstant(Register + 2, &g_sceneLighting.direction, 1);
				D3DDevice_SetVertexShaderConstant(Register + 3, &g_sceneLighting.halfVector, 1);
				return 0;
			default:
				return E_INVALIDARG;
			}
			TransformDirection((D3DVECTOR *)g_shaderConstants, light, *g_gameGL->m_lplpMMatrixCurrentMatrix);
			D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
			return 0;
		} else if (mode & 0xF00) {
			switch (mode) {
			case eSHADERCONSTANT_LITMATERIAL: {
				// The material is five rows of four floats, as eSHADERCONSTANT_MATERIAL hands it over.
				D3DVECTOR4 * row = (D3DVECTOR4 *)g_material;
				ElementMulAdd(g_shaderConstants, (float *)&g_sceneLighting.ambient, (float *)&row[1], (float *)&row[3]);
				elementMul((D3DVECTOR *)&g_shaderConstants[4], (D3DVECTOR *)&row[0],
						(D3DVECTOR *)&g_sceneLighting.light.Diffuse);
				g_shaderConstants[7] = row[0].w;
				elementMul((D3DVECTOR *)&g_shaderConstants[8], (D3DVECTOR *)&row[2],
						(D3DVECTOR *)&g_sceneLighting.light.Specular);
				g_shaderConstants[12] = row[4].x;
				g_shaderConstants[13] = row[4].y;
				g_shaderConstants[14] = row[4].z;
				g_shaderConstants[15] = 0.0f;
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 4);
				return 0;
			}
			case eSHADERCONSTANT_MATERIAL:
				D3DDevice_SetVertexShaderConstant(Register, g_material, 5);
				return 0;
			}
			return E_INVALIDARG;
		} else if (mode & 0xF000) {
			float * m;
			switch (mode) {
			case eSHADERCONSTANT_TRANSFORMZ:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[2];
				g_shaderConstants[1] = m[6];
				g_shaderConstants[2] = m[10];
				g_shaderConstants[3] = m[14];
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_TRANSFORMY:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[1];
				g_shaderConstants[1] = m[5];
				g_shaderConstants[2] = m[9];
				g_shaderConstants[3] = m[13];
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_TRANSFORMX:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[0];
				g_shaderConstants[1] = m[4];
				g_shaderConstants[2] = m[8];
				g_shaderConstants[3] = m[12];
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_DIRECTIONX:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[0];
				g_shaderConstants[1] = m[4];
				g_shaderConstants[2] = m[8];
				vNormalized((D3DVECTOR *)g_shaderConstants, (D3DVECTOR *)g_shaderConstants);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_DIRECTIONZ:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[2];
				g_shaderConstants[1] = m[6];
				g_shaderConstants[2] = m[10];
				vNormalized((D3DVECTOR *)g_shaderConstants, (D3DVECTOR *)g_shaderConstants);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			case eSHADERCONSTANT_DIRECTIONY:
				m = *g_gameGL->m_lplpMMatrixCurrentMatrix;
				g_shaderConstants[0] = m[1];
				g_shaderConstants[1] = m[5];
				g_shaderConstants[2] = m[9];
				vNormalized((D3DVECTOR *)g_shaderConstants, (D3DVECTOR *)g_shaderConstants);
				D3DDevice_SetVertexShaderConstant(Register, g_shaderConstants, 1);
				return 0;
			}
			return E_INVALIDARG;
		}
		return E_INVALIDARG;
	} else {
		D3DDevice_SetVertexShaderConstant(Register, pConstantData, mode);
		return 0;
	}
}

// Address: 0x0014E1F0
// Status: matching
ULONG __stdcall CVertexShader::AddRef() {
	return ++this->refCount;
}

// Address: 0x0014E200
// Status: matching
HRESULT __stdcall CVertexShader::QueryInterface(REFIID iid, void * * out) {
	if (IsEqualIID(iid, IID_CVertexShader)) {
		*out = this;
		this->AddRef();
		return 0;
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x0014E240
// Status: matching
HRESULT CVertexShader::CreateVertexShader(DWORD * out, DWORD * function) {
	DWORD declaration[20];
	DWORD * pDeclaration;
	DWORD handle;
	HRESULT hr = E_INVALIDARG;
	if (function != NULL) {
		DWORD value = this->declaration;
		if (value & 0xFFFF0000) {
			pDeclaration = (DWORD *)value;
		} else {
			hr = this->sub.WriteVertexDeclaration(value, declaration, this->streamCount);
			pDeclaration = declaration;
			if (hr < 0) {
				return hr;
			}
		}
		handle = 0;
		hr = D3DDevice_CreateVertexShader(pDeclaration, function, &handle, 0);
		if (hr >= 0) {
			*out = handle;
		}
	}
	return hr;
}

// Address: 0x0014E430
// Status: matching
// mode as in LoadShader
HRESULT __stdcall CMGameGL::CreateVertexShader(DWORD declaration, DWORD * function, DWORD mode, CVertexShader * * out) {
	CVertexShader * obj = new CVertexShader;
	HRESULT hr;
	if (obj != NULL) {
		hr = obj->QueryInterface(IID_CVertexShader, (void * *)&obj);
		if (hr >= 0) {
			hr = obj->LoadShader(declaration, function, mode);
			if (hr >= 0) {
				*out = obj;
				return 0;
			}
		}
		if (obj != NULL) {
			delete obj;
		}
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0014E2B0
// Status: matching
ULONG __stdcall CVertexShader::Release() {
	if (--this->refCount == 0) {
		D3DDevice_DeleteVertexShader(this->sub.handle);
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x0014E2F0
// Status: matching
// mode is eLOAD_MEMORY or eLOAD_FILE, with the number of the streams in the bits above.
HRESULT CVertexShader::LoadShader(DWORD declaration, DWORD * function, DWORD mode) {
	HRESULT hr;
	this->declaration = declaration;
	if (declaration & 0xFFFF0000) {
		this->vertexSize = 0;
	} else {
		this->vertexSize = this->sub.GetVertexSize(declaration);
	}
	this->streamCount = 1;
	if (mode & eLOAD_STREAMSMASK) {
		this->streamCount = (mode >> 8) & 0xF;
		mode &= ~eLOAD_STREAMSMASK;
	}
	if (mode == eLOAD_MEMORY) {
		DWORD handle = this->declaration;
		hr = this->CreateVertexShader(&handle, function);
		if (hr >= 0) {
			this->sub.handle = handle;
		}
	} else if (mode == eLOAD_FILE) {
		HANDLE hFile = CreateFile((LPCSTR)function, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile != INVALID_HANDLE_VALUE) {
			DWORD size = GetFileSize(hFile, NULL);
			void * mem = GlobalAlloc(GPTR, size);
			if (mem != NULL) {
				ReadFromFile(hFile, mem, size);
				DWORD handle = this->declaration;
				hr = this->CreateVertexShader(&handle, (DWORD *)mem);
				if (hr >= 0) {
					this->sub.handle = handle;
				}
				GlobalFree(mem);
			} else {
				hr = E_OUTOFMEMORY;
			}
			FlushAndCloseFile(hFile);
		} else {
			hr = E_FAIL;
		}
	} else {
		hr = E_NOTIMPL;
	}
	if (hr >= 0) {
		g_gameGL->AddResource(this);
	}
	return hr;
}
