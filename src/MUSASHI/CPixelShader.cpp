/* JSRF Decompilation: MUSASHI/CPixelShader.cpp
The pixel shader, and the function of CMGameGL that makes it.
*/

#include "MGameGL.hpp"

// Address: 0x001539B0
// Status: matching
// mode as in LoadPixelShader
HRESULT __stdcall CMGameGL::CreatePixelShader(DWORD * data, int mode, CPixelShader * * out) {
	if (this->pixelShadersSupported != 0) {
		CPixelShader * shader = new CPixelShader;
		HRESULT hr;
		if (shader != NULL) {
			hr = shader->QueryInterface(IID_CPixelShader, (void * *)&shader);
			if (hr >= 0) {
				hr = shader->LoadPixelShader(data, mode);
				if (hr >= 0) {
					*out = shader;
					return this->pixelShadersSupported == 0;
				}
			}
			if (shader != NULL) {
				delete shader;
			}
			*out = NULL;
			return hr;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_NOTIMPL;
}

// Address: 0x00153760
// Status: matching
HRESULT __stdcall CPixelShader::SelectPixelShader() {
	D3DDevice_SetPixelShader(this->handle);
	return 0;
}

// Address: 0x00153780
// Status: matching
void __stdcall CPixelShader::DeselectPixelShader() {
	D3DDevice_SetPixelShader(0);
}

// Address: 0x00153790
// Status: matching
HRESULT __stdcall CPixelShader::SetPixelShaderConstant(DWORD reg, void * data, DWORD count) {
	D3DDevice_SetPixelShaderConstant(reg, data, count);
	return 0;
}

// Address: 0x001537B0
// Status: matching
ULONG __stdcall CPixelShader::AddRef() {
	return ++this->refCount;
}

// Address: 0x001537C0
// Status: matching
HRESULT __stdcall CPixelShader::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CPixelShader)) {
		*ppvObject = this;
		this->AddRef();
		return 0;
	}
	*ppvObject = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00153800
// Status: matching
// Inline: LoadPixelShader has it inline for eLOAD_MEMORY and calls it for eLOAD_FILE, which is what the compiler
// does with an inline function here as well.
// data is a compiled shader: 'PSB0', then a D3DPIXELSHADERDEF.
inline HRESULT CPixelShader::CreatePixelShader(DWORD * out, DWORD * data) {
	HRESULT hr = E_INVALIDARG;
	if (data != NULL) {
		DWORD handle = 0;
		if (data[0] == MAKEFOURCC('P', 'S', 'B', '0')) {
			D3DDevice_CreatePixelShader((D3DPIXELSHADERDEF *)(data + 1), &handle);
			hr = 0;
			*out = handle;
		} else {
			return E_FAIL;
		}
	}
	return hr;
}

// Address: 0x00153850
// Status: matching
ULONG __stdcall CPixelShader::Release() {
	if (--this->refCount == 0) {
		D3DDevice_DeletePixelShader(this->handle);
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x00153890
// Status: matching
// mode is eLOAD_MEMORY, of a compiled shader, or eLOAD_FILE.
HRESULT CPixelShader::LoadPixelShader(DWORD * data, int mode) {
	HRESULT hr;
	if (mode == eLOAD_MEMORY) {
		DWORD handle = 0;
		hr = this->CreatePixelShader(&handle, data);
		if (hr >= 0) {
			this->handle = handle;
		}
	} else if (mode == eLOAD_FILE) {
		HANDLE file = CreateFile((LPCSTR)data, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (file != INVALID_HANDLE_VALUE) {
			DWORD size = GetFileSize(file, NULL);
			void * mem = GlobalAlloc(GPTR, size);
			if (mem != NULL) {
				ReadFromFile(file, mem, size);
				DWORD handle = 0;
				hr = this->CreatePixelShader(&handle, (DWORD *)mem);
				if (hr >= 0) {
					this->handle = handle;
				}
				GlobalFree(mem);
			} else {
				hr = E_OUTOFMEMORY;
			}
			FlushAndCloseFile(file);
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
