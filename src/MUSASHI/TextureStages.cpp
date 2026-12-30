/* JSRF Decompilation: MUSASHI/TextureStages.cpp
The states of CMGameGL for the texture stages.
*/

#include "MGameGL.hpp"

// Address: 0x0022E644
float g_defaultBumpEnvMatrix[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
// Address: 0x0022E654
DWORD g_magFilterModes[5] = { 1, 2, 0, 0, 5 };

// Address: 0x0014FDE0
// Status: matching
HRESULT __stdcall CMGameGL::setTextureByIndex(UINT stage, int index) {
	if (index < (int)g_textureCount) {
		D3DTexture * texture;
		if (index != -1) {
			texture = g_textures[index];
		} else {
			texture = NULL;
		}
		D3DDevice_SetTexture(stage, texture);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x0014FE30
// Status: matching
HRESULT __stdcall CMGameGL::setTexCoordIndex(DWORD stage, DWORD value) {
	D3DDevice_SetTextureStageState(stage, D3DTSS_TEXCOORDINDEX, value);
	return 0;
}

// Address: 0x0014FE50
// Status: matching
HRESULT __stdcall CMGameGL::SetTextureFactor(DWORD factor) {
	D3DDevice_SetRenderState(D3DRS_TEXTUREFACTOR, factor);
	return 0;
}

// Address: 0x0014FE60
// Status: matching
// NULL is the matrix that changes nothing.
HRESULT __stdcall CMGameGL::SetBumpEnvMatrix(DWORD stage, DWORD * matrix) {
	if (matrix != NULL) {
		D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT00, matrix[0]);
		D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT01, matrix[1]);
		D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT10, matrix[2]);
		D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT11, matrix[3]);
		return 0;
	}
	D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT00, *(DWORD *)&g_defaultBumpEnvMatrix[0]);
	D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT01, *(DWORD *)&g_defaultBumpEnvMatrix[1]);
	D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT10, *(DWORD *)&g_defaultBumpEnvMatrix[2]);
	D3DDevice_SetTextureStageState(stage, D3DTSS_BUMPENVMAT11, *(DWORD *)&g_defaultBumpEnvMatrix[3]);
	return 0;
}

// Address: 0x0014FEF0
// Status: matching
// setting is an eTEXTUREOP or the address of a TextureOpSetting.
HRESULT __stdcall CMGameGL::setTextureOps(UINT stage, DWORD setting) {
	DWORD arg = stage ? D3DTA_CURRENT : D3DTA_DIFFUSE;
	switch (setting) {
	case eTEXTUREOP_DISABLE:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		return 0;
	case eTEXTUREOP_MODULATECOLOUR:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_MODULATE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_MODULATE:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_MODULATE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_ADDCOLOUR:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_ADD);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_ADD:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_ADD);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_ADD);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_SELECTTEXTURE:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		return 0;
	case eTEXTUREOP_BLENDTEXTUREALPHA:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_BLENDTEXTUREALPHA);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_BUMPENVMAP:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_BUMPENVMAPLUMINANCE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_BLENDFACTORCOLOUR:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_BLENDFACTORALPHA);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	case eTEXTUREOP_BLENDFACTOR:
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_BLENDFACTORALPHA);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, arg);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_BLENDFACTORALPHA);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, arg);
		return 0;
	default: {
		TextureOpSetting * ops = (TextureOpSetting *)setting;
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, ops->colorOp);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG1, ops->colorArg1);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORARG2, ops->colorArg2);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, ops->alphaOp);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG1, ops->alphaArg1);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAARG2, ops->alphaArg2);
		return 0;
	}
	}
}

// Address: 0x00150130
// Status: matching
HRESULT __stdcall CMGameGL::SetTexCoordGen(DWORD stage, DWORD value) {
	D3DDevice_SetTextureStageState(stage, D3DTSS_TEXTURETRANSFORMFLAGS, value & 0xFFFF);
	D3DDevice_SetTextureStageState(stage, D3DTSS_TEXCOORDINDEX, value & 0xFFFF0000);
	return 0;
}

// Address: 0x00150170
// Status: matching
// The value is an eADDRESSMODE; all three coordinates are set to it.
HRESULT __stdcall CMGameGL::SetAddressMode(UINT stage, UINT value) {
	if ((value & eADDRESSMODE_AXES) == 0) {
		value |= eADDRESSMODE_AXES;
	}
	switch (value & ~eADDRESSMODE_AXES) {
	case eADDRESSMODE_CLAMP:
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSW, D3DTADDRESS_CLAMP);
		return 0;
	case eADDRESSMODE_WRAP:
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSW, D3DTADDRESS_WRAP);
		return 0;
	case eADDRESSMODE_MIRROR:
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSU, D3DTADDRESS_MIRROR);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSV, D3DTADDRESS_MIRROR);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSW, D3DTADDRESS_MIRROR);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x001501F0
// Status: matching
HRESULT __stdcall CMGameGL::SetTextureFilter(UINT stage, UINT value) {
	if (value < 5) {
		D3DDevice_SetTextureStageState(stage, D3DTSS_MAGFILTER, g_magFilterModes[value]);
		D3DDevice_SetTextureStageState(stage, D3DTSS_MINFILTER, value ? D3DTEXF_LINEAR : D3DTEXF_POINT);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00150240
// Status: matching
HRESULT __stdcall CMGameGL::SetMipFilterPoint(UINT stage, BOOL value) {
	D3DDevice_SetTextureStageState(stage, D3DTSS_MIPFILTER, value ? D3DTEXF_POINT : D3DTEXF_NONE);
	return 0;
}

// Address: 0x00150280
// Status: matching
HRESULT __stdcall CMGameGL::SetMipFilterLinear(UINT stage, BOOL value) {
	D3DDevice_SetTextureStageState(stage, D3DTSS_MIPFILTER, value ? D3DTEXF_LINEAR : D3DTEXF_NONE);
	return 0;
}

// Address: 0x001502C0
// Status: matching
HRESULT __stdcall CMGameGL::setMipMapLODBias(UINT stage, float value) {
	D3DDevice_SetTextureStageState(stage, D3DTSS_MIPMAPLODBIAS, *(DWORD *)&value);
	return 0;
}

// Address: 0x001502F0
// Status: matching
HRESULT __stdcall CMGameGL::SetTextureState(DWORD stage, int type, DWORD value) {
	D3DDevice_SetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)type, value);
	return 0;
}
