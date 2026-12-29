// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The state that is sent to the hardware only when something is drawn. */
#include "precomp.hpp"

#define D3DALIGN __declspec(align(16))

// d3di.hpp color helpers. D3DVAL's outer parentheses matter: they make VC7 schedule
// the 1/255 multiply after the next channel's integer setup.
#define RGBA_GETRED(rgb)        (((rgb) >> 16) & 0xff)
#define RGBA_GETGREEN(rgb)      (((rgb) >> 8) & 0xff)
#define RGBA_GETBLUE(rgb)       ((rgb) & 0xff)
#define D3DVAL(val) ((float)(val))

namespace D3D {

// Address: 0x001950A0
// Status: matching
// Constructs the NV097_SET_COLOR_MATERIAL register.
DWORD GetColorMaterial()
{
    DWORD colorMaterial = 0;

    if (D3D__RenderState[D3DRS_COLORVERTEX])
    {
        for (DWORD i = 0; i < 8; i++)
        {
            colorMaterial <<= 2;
            colorMaterial
                |= D3D__RenderState[D3DRS_BACKSPECULARMATERIALSOURCE + i];
        }

        CDevice *pDevice = g_pDevice;

        // We cannot use specular or diffuse if we do not have them.

        if (!(pDevice->m_pVertexShader->Flags & VERTEXSHADER_HASDIFFUSE))
            colorMaterial &= ~0x0055;

        if (!(pDevice->m_pVertexShader->Flags & VERTEXSHADER_HASSPECULAR))
            colorMaterial &= ~0x00aa;

        if (!(pDevice->m_pVertexShader->Flags & VERTEXSHADER_HASBACKDIFFUSE))
            colorMaterial &= ~0x5500;

        if (!(pDevice->m_pVertexShader->Flags & VERTEXSHADER_HASBACKSPECULAR))
            colorMaterial &= ~0xaa00;
    }

    return colorMaterial;
}

// Address: 0x0019B0F8
// Used by LazySetLights.
D3DCONST D3DVECTOR g_EyeDirection = { 0.0f, 0.0f, -1.0f };

// Address: 0x0019B0F0
const float FLOAT_64 = 64.0f;

// Address: 0x0019B0F4
const float MAX_FOG_SCALE = 8192.0f;

// Address: 0x00195140
// Status: matching
// For point sprites, Xbox takes everything from texture stage 3, not 0.
void WINAPI LazySetPointParams(
    CDevice *pDevice)
{
    PPUSH pPush = pDevice->StartPush();

    FLOAT min = Floatify(D3D__RenderState[D3DRS_POINTSIZE_MIN]);
    FLOAT max = Floatify(D3D__RenderState[D3DRS_POINTSIZE_MAX]);
    FLOAT size = Floatify(D3D__RenderState[D3DRS_POINTSIZE]);

    BOOL pointScaleEnable = D3D__RenderState[D3DRS_POINTSCALEENABLE];

    if (!pointScaleEnable)
    {
        // The point size is already relative to the viewport size with
        // scale-enable, so only adjust it here.

        size *= pDevice->m_SuperSampleScale;

        if (size < min)
            size = min;
        if (size > max)
            size = max;
        if (size > FLOAT_64)
            size = FLOAT_64;
    }
    else
    {
        FLOAT height = (FLOAT) pDevice->m_Viewport.Height;

        FLOAT a = Floatify(D3D__RenderState[D3DRS_POINTSCALE_A]);
        FLOAT b = Floatify(D3D__RenderState[D3DRS_POINTSCALE_B]);
        FLOAT c = Floatify(D3D__RenderState[D3DRS_POINTSCALE_C]);

        // The T&L hardware computes
        //
        //      MIN <= PointSize/sqrt(k0 + k1d + k2d*d) <= MAX
        //
        // The point parameter methods pre-calculate some terms of the
        // equation; delta is duplicated into all three components of the
        // triple since only one of them is picked up downstream.

        FLOAT delta = max - min;
        FLOAT factor = delta / (size * height);
        factor *= factor;

        PushCount(pPush, NV097_SET_POINT_PARAMS(0), 8);

        FLOAT *pParam = (FLOAT *) pPush + 1;
        *(pParam + 0) = a * factor;
        *(pParam + 1) = b * factor;
        *(pParam + 2) = c * factor;
        *(pParam + 3) = delta;
        *(pParam + 4) = delta;
        *(pParam + 5) = delta;
        *(pParam + 6) = -min / delta;
        *(pParam + 7) = min;

        pPush += 9;
    }

    Push2(pPush,
          NV097_SET_POINT_PARAMS_ENABLE,
          pointScaleEnable,
          D3D__RenderState[D3DRS_POINTSPRITEENABLE]);

    DWORD fixedSize = Round(8.0f * size);

    // Clamp 64.0 and greater to the hardware maximum of 63.875.

    if (fixedSize > 0x1ff)
        fixedSize = 0x1ff;

    Push1(pPush + 3, NV097_SET_POINT_SIZE, fixedSize);

    pDevice->EndPush(pPush + 5);
}

// Address: 0x001952B0
// Status: matching
void WINAPI LazySetShaderStageProgram(
    CDevice *pDevice)
{
    INT stage;
    DWORD shaderStageProgram = 0;

    if (pDevice->m_pPixelShader == NULL)
    {
        for (stage = 3; stage >= 0; stage--)
        {
            DWORD shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_2D_PROJECTIVE;

            D3DBaseTexture *pTexture = pDevice->m_Textures[stage];

            if (pTexture == NULL)
            {
                shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_NONE;
            }
            else if ((stage != 0) &&
                     (D3D__TextureState[stage - 1][D3DTSS_COLOROP]
                      == D3DTOP_BUMPENVMAP))
            {
                shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_BUMPENVMAP;
            }
            else if ((stage != 0) &&
                     (D3D__TextureState[stage - 1][D3DTSS_COLOROP]
                      == D3DTOP_BUMPENVMAPLUMINANCE))
            {
                shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_BUMPENVMAP_LUMINANCE;
            }
            else if (pTexture->Format & NV097_SET_TEXTURE_FORMAT_CUBEMAP_ENABLE)
            {
                shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_CUBE_MAP;
            }
            else if ((pTexture->Format & NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY) ==
                     NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY_THREE)
            {
                shaderMode = NV097_SET_SHADER_STAGE_PROGRAM_3D_PROJECTIVE;
            }

            shaderStageProgram = (shaderStageProgram << 5) | shaderMode;
        }
    }
    else
    {
        DWORD PSShaderStageProgram = pDevice->m_PSShaderStageProgram;

        if (pDevice->m_ShaderAdjustsTexMode == 0)
        {
            // Do not adjust the shader stage program.

            shaderStageProgram = PSShaderStageProgram;
        }
        else
        {
            // Adjust the shader stage program according to the set textures.

            for (stage = 3; stage >= 0; stage--)
            {
                DWORD shaderMode = (PSShaderStageProgram >> (stage * 5)) & 0x1f;

                D3DBaseTexture *pTexture = pDevice->m_Textures[stage];

                if ((pTexture == NULL) &&
                    (shaderMode != PS_TEXTUREMODES_PASSTHRU) &&
                    (shaderMode != PS_TEXTUREMODES_CLIPPLANE) &&
                    (shaderMode != PS_TEXTUREMODES_DOT_ZW) &&
                    (shaderMode != PS_TEXTUREMODES_DOTPRODUCT))
                {
                    // No texture set but the texture mode requires one.

                    shaderMode = PS_TEXTUREMODES_NONE;
                }
                else if ((shaderMode >= PS_TEXTUREMODES_PROJECT2D) &&
                         (shaderMode <= PS_TEXTUREMODES_CUBEMAP))
                {
                    DWORD colorFormat = pTexture->Format & NV097_SET_TEXTURE_FORMAT_COLOR;

                    if (pTexture->Format & NV097_SET_TEXTURE_FORMAT_CUBEMAP_ENABLE)
                    {
                        shaderMode = PS_TEXTUREMODES_CUBEMAP;
                    }
                    else if (((pTexture->Format & NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY)
                                == NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY_THREE) ||
                             ((colorFormat >= NV097_SET_TEXTURE_FORMAT_COLOR_SZ_DEPTH_X8_Y24_FIXED) &&
                              (colorFormat <= NV097_SET_TEXTURE_FORMAT_COLOR_LU_IMAGE_DEPTH_Y16_FLOAT)))
                    {
                        shaderMode = PS_TEXTUREMODES_PROJECT3D;
                    }
                    else
                    {
                        shaderMode = PS_TEXTUREMODES_PROJECT2D;
                    }
                }
                else if ((shaderMode == PS_TEXTUREMODES_DOT_STR_3D) ||
                         (shaderMode == PS_TEXTUREMODES_DOT_STR_CUBE))
                {
                    if (pTexture->Format & NV097_SET_TEXTURE_FORMAT_CUBEMAP_ENABLE)
                    {
                        shaderMode = PS_TEXTUREMODES_DOT_STR_CUBE;
                    }
                    else
                    {
                        shaderMode = PS_TEXTUREMODES_DOT_STR_3D;
                    }
                }

                shaderStageProgram = (shaderStageProgram << 5) | shaderMode;
            }
        }
    }

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_SHADER_STAGE_PROGRAM, shaderStageProgram);

    pDevice->EndPush(pPush + 2);
}

// Minification filter encodings indexed by [MinFilter - 1][MipFilter] (state.cpp's copy is the one the link keeps).

// Address: 0x00195420
// Status: matching
// Corresponds to nvSetKelvinTextureState.
void WINAPI LazySetTextureState(
    CDevice *pDevice)
{
    DWORD dirtyFlags = D3D__DirtyFlags;

    for (DWORD stage = 0; stage < 4; stage++, dirtyFlags >>= 1)
    {
        if (dirtyFlags & 1)
        {
            DWORD *pTextureStates = D3D__TextureState[stage];

            DWORD texCoordIndex = pTextureStates[28] & 0xffff;

            DWORD address
                = pTextureStates[0]
                | (pTextureStates[1] << 8)
                | (pTextureStates[2] << 16)
                | D3D__RenderState[88 + texCoordIndex];

            // The D3D maximum mip level is the OpenGL minimum level; the D3D
            // minimum is always the end of the chain.

            DWORD control0
                = (pTextureStates[7] << 26)
                | 0x0003ffc0
                | pTextureStates[11]
                | pTextureStates[9];

            if (pDevice->m_Textures[stage] != NULL)
            {
                control0 |= 0x40000000;
            }

            DWORD minFilter = pTextureStates[4];
            DWORD magFilter = pTextureStates[3];
            DWORD convolutionKernel = 0x2000;

            if ((minFilter >= D3DTEXF_ANISOTROPIC) ||
                (magFilter >= D3DTEXF_ANISOTROPIC))
            {
                if ((minFilter > D3DTEXF_ANISOTROPIC) ||
                    (magFilter > D3DTEXF_ANISOTROPIC))
                {
                    // Convolution always wins if it is mixed with something
                    // else; Gaussian always wins over Quincunx.

                    if ((minFilter == D3DTEXF_GAUSSIANCUBIC) ||
                        (magFilter == D3DTEXF_GAUSSIANCUBIC))
                    {
                        convolutionKernel = 0x4000;
                    }

                    convolutionKernel |= 0x00070000;
                    minFilter = D3DTEXF_LINEAR;
                    magFilter = 4;
                }
                else
                {
                    // If either filter is anisotropic, use anisotropic.

                    DWORD maxAnisotropy = pTextureStates[8];

                    if (maxAnisotropy == 0)
                    {
                        minFilter = D3DTEXF_POINT;
                        magFilter = D3DTEXF_POINT;
                    }
                    else
                    {
                        maxAnisotropy--;
                        minFilter = D3DTEXF_LINEAR;
                        magFilter = D3DTEXF_LINEAR;
                    }

                    control0 |= maxAnisotropy << 4;
                }
            }

            pDevice->m_TextureControl0Enabled[stage] = control0 | 0x40000000;

            INT lodBias = Round(256.0f * (Floatify(pTextureStates[6])
                                          + pDevice->m_SuperSampleLODBias));

            if (lodBias < -0x1000)
                lodBias = -0x1000;
            if (lodBias > 0xfff)
                lodBias = 0xfff;

            // When doing bump mapping, the color-sign state is overridden.

            DWORD colorSign = (pTextureStates[D3DTSS_COLOROP] >= D3DTOP_BUMPENVMAP)
                ? 0xc0000000
                : pTextureStates[10];

            DWORD filter
                = (lodBias & 0x1fff)
                | convolutionKernel
                | MinFilter(minFilter, pTextureStates[5])
                | (magFilter << 24)
                | colorSign;

            PPUSH pPush = pDevice->StartPush();

            Push2(pPush, NV097_SET_TEXTURE_ADDRESS(stage), address, control0);
            Push1(pPush + 3, NV097_SET_TEXTURE_FILTER(stage), filter);

            pDevice->EndPush(pPush + 5);
        }
    }
}

// Address: 0x00195610
// Status: matching
// Corresponds to nvSetKelvinSpecularFogCombiner.
void WINAPI LazySetSpecFogCombiner(
    CDevice *pDevice)
{
    PPUSH pPush;
    FLOAT bias;
    FLOAT scale;
    DWORD fogMode;
    DWORD control0;

    // The current passthrough program is dependent on the fog type (usually
    // no passthrough program is selected, so this is a quick early-out).

    CommonSetPassthroughProgram(pDevice);

    // The final alpha is just taken from G.

    DWORD control1 = 0x1c80;

    if (D3D__RenderState[D3DRS_FOGENABLE])
    {
        // Unlike with the Nvidia driver, D3DRS_FOGVERTEXMODE is not
        // supported, since the chip does not actually do vertex fog.

        DWORD fogTableMode = D3D__RenderState[D3DRS_FOGTABLEMODE];
        FLOAT fogTableStart = Floatify(D3D__RenderState[D3DRS_FOGSTART]);
        FLOAT fogTableEnd = Floatify(D3D__RenderState[D3DRS_FOGEND]);
        FLOAT fogTableDensity = Floatify(D3D__RenderState[D3DRS_FOGDENSITY]);

        DWORD fogGenMode = D3D__RenderState[D3DRS_RANGEFOGENABLE]
                         ? NV097_SET_FOG_GEN_MODE_V_RADIAL
                         : NV097_SET_FOG_GEN_MODE_V_PLANAR;

        if (fogTableMode == D3DFOG_NONE)
        {
            // User-supplied fog (neither table nor vertex).

            bias = 1.0f;
            scale = 1.0f;
            fogMode = NV097_SET_FOG_MODE_V_LINEAR;
            fogGenMode = NV097_SET_FOG_GEN_MODE_V_SPEC_ALPHA;
        }
        else if (fogTableMode == D3DFOG_LINEAR)
        {
            FLOAT fogTableLinearScale;

            if (fogTableEnd != fogTableStart)
            {
                fogTableLinearScale = 1.0f / (fogTableEnd - fogTableStart);
            }
            else
            {
                fogTableLinearScale = MAX_FOG_SCALE;
            }

            bias = 1.0f + fogTableEnd * fogTableLinearScale;
            scale = -fogTableLinearScale;
            fogMode = NV097_SET_FOG_MODE_V_LINEAR;
        }
        else if (fogTableMode == D3DFOG_EXP)
        {
            bias = 1.5f;
            scale = -fogTableDensity * (1.0f / (2.0f * 5.5452f));
            fogMode = NV097_SET_FOG_MODE_V_EXP;
        }
        else
        {
            bias = 1.5f;

            // This is -fogTableDensity * (1 / (2 * sqrt(5.5452))).

            scale = -fogTableDensity * (1.0f / (2.0f * 2.354824834249885f));
            fogMode = NV097_SET_FOG_MODE_V_EXP2;
        }

        pPush = pDevice->StartPush();

        Push2(pPush, NV097_SET_FOG_GEN_MODE, fogGenMode, TRUE);
        Push1(pPush + 3, NV097_SET_FOG_MODE, fogMode);
        Push3f(pPush + 5, NV097_SET_FOG_PARAMS(0), bias, scale, 0.0f);

        // Only update the final combiner if there is no active pixel shader
        // that uses it.

        if ((pDevice->m_pPixelShader == NULL) ||
            ((pDevice->m_pPixelShader != NULL) && (pDevice->m_ShaderUsesSpecFog == 0)))
        {
            // A is the fog factor, obtained from fog alpha, C is the fog
            // color, D is not used.

            control0 = 0x130c0300 + (D3D__RenderState[D3DRS_SPECULARENABLE] ? 0x20000 : 0);

            Push2(pPush + 9, NV097_SET_COMBINER_SPECULAR_FOG_CW0, control0, control1);
            pDevice->EndPush(pPush + 12);
        }
        else
        {
            pDevice->EndPush(pPush + 9);
        }
    }
    else
    {
        // No fog, just output diffuse (+ specular).

        pPush = pDevice->StartPush();

        Push1(pPush, NV097_SET_FOG_ENABLE, FALSE);

        if ((pDevice->m_pPixelShader == NULL) ||
            ((pDevice->m_pPixelShader != NULL) && (pDevice->m_ShaderUsesSpecFog == 0)))
        {
            if (D3D__RenderState[D3DRS_SPECULARENABLE])
            {
                control0 = 0xe;
            }
            else
            {
                control0 = 0xc;
            }

            Push2(pPush + 2, NV097_SET_COMBINER_SPECULAR_FOG_CW0, control0, control1);
            pDevice->EndPush(pPush + 5);
        }
        else
        {
            pDevice->EndPush(pPush + 2);
        }
    }
}

__forceinline void Set4f(FLOAT *p, FLOAT a, FLOAT b, FLOAT c, FLOAT d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}

// Routines to set texture transform matrices.  The name is the in/out
// coordinate counts and the projected flag.  The destination is a matrix in
// the form of four rows of four floats.

// (s,t,1.0) in, (s,t,1.0) out
__forceinline void SetTextureTransformMatrixType220(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, 0.0f,         pMatrix->_31);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, 0.0f,         pMatrix->_32);
    Set4f(pDst + 8,  0.0f,         0.0f,         0.0f,         0.0f        );
    Set4f(pDst + 12, 0.0f,         0.0f,         0.0f,         1.0f        );
}

// (s,t,1.0) in, (s,t,r,1.0) out
__forceinline void SetTextureTransformMatrixType230(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, 0.0f,         pMatrix->_31);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, 0.0f,         pMatrix->_32);
    Set4f(pDst + 8,  pMatrix->_13, pMatrix->_23, 0.0f,         pMatrix->_33);
    Set4f(pDst + 12, 0.0f,         0.0f,         0.0f,         1.0f        );
}

// (s,t,1.0) in, (s,t,q) out
__forceinline void SetTextureTransformMatrixType231(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, 0.0f,         pMatrix->_31);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, 0.0f,         pMatrix->_32);
    Set4f(pDst + 8,  0.0f,         0.0f,         0.0f,         0.0f        );
    Set4f(pDst + 12, pMatrix->_13, pMatrix->_23, 0.0f,         pMatrix->_33);
}

// (s,t,1.0) in, (s,t,r,q) out
__forceinline void SetTextureTransformMatrixType241(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, 0.0f,         pMatrix->_31);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, 0.0f,         pMatrix->_32);
    Set4f(pDst + 8,  pMatrix->_13, pMatrix->_23, 0.0f,         pMatrix->_33);
    Set4f(pDst + 12, pMatrix->_14, pMatrix->_24, 0.0f,         pMatrix->_34);
}

// (s,t,r,1.0) in, (s,t,1.0) out
__forceinline void SetTextureTransformMatrixType320(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, pMatrix->_31, pMatrix->_41);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, pMatrix->_32, pMatrix->_42);
    Set4f(pDst + 8,  0.0f,         0.0f,         0.0f,         0.0f        );
    Set4f(pDst + 12, 0.0f,         0.0f,         0.0f,         1.0f        );
}

// (s,t,r,1.0) in, (s,t,r,1.0) out
__forceinline void SetTextureTransformMatrixType330(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, pMatrix->_31, pMatrix->_41);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, pMatrix->_32, pMatrix->_42);
    Set4f(pDst + 8,  pMatrix->_13, pMatrix->_23, pMatrix->_33, pMatrix->_43);
    Set4f(pDst + 12, 0.0f,         0.0f,         0.0f,         1.0f        );
}

// (s,t,r,1.0) in, (s,t,q) out
__forceinline void SetTextureTransformMatrixType331(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, pMatrix->_31, pMatrix->_41);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, pMatrix->_32, pMatrix->_42);
    Set4f(pDst + 8,  0.0f,         0.0f,         0.0f,         0.0f        );
    Set4f(pDst + 12, pMatrix->_13, pMatrix->_23, pMatrix->_33, pMatrix->_43);
}

// (s,t,r,1.0) in, (s,t,r,q) out
__forceinline void SetTextureTransformMatrixType341(FLOAT *pDst, CONST D3DMATRIX *pMatrix)
{
    Set4f(pDst + 0,  pMatrix->_11, pMatrix->_21, pMatrix->_31, pMatrix->_41);
    Set4f(pDst + 4,  pMatrix->_12, pMatrix->_22, pMatrix->_32, pMatrix->_42);
    Set4f(pDst + 8,  pMatrix->_13, pMatrix->_23, pMatrix->_33, pMatrix->_43);
    Set4f(pDst + 12, pMatrix->_14, pMatrix->_24, pMatrix->_34, pMatrix->_44);
}

// Address: 0x001957F0
// Status: matching
// Corresponds to nvSetKelvinTextureTransform.
void WINAPI LazySetTextureTransform(
    CDevice *pDevice)
{
    PPUSH pPush;
    DWORD stage;
    DWORD inCount;

    // Make sure we do not whack the constant registers if we are running a
    // vertex program.

    if (!(pDevice->m_pVertexShader->Flags & (VERTEXSHADER_PROGRAM |
                                             VERTEXSHADER_PASSTHROUGH)))
    {
        for (stage = 0; stage < 4; stage++)
        {
            DWORD transformFlags = D3D__TextureState[stage][21];

            pPush = pDevice->StartPush();

            if (transformFlags == 0)
            {
                // Disable the transform.

                Push1(pPush, NV097_SET_TEXTURE_MATRIX_ENABLE(stage), FALSE);

                pDevice->EndPush(pPush + 2);
            }
            else
            {
                // Enable the transform.

                DWORD texCoord = D3D__TextureState[stage][28];

                DWORD texgen = texCoord & 0xffff0000;

                if (texgen)
                {
                    inCount = 3;
                }
                else
                {
                    DWORD index = texCoord & 0xffff;

                    // If the index is invalid, just use (0, 0).

                    inCount = (pDevice->m_pVertexShader->Dimensionality
                                >> (8 * index)) & 0xff;

                    if (inCount == 0)
                        inCount = 2;
                }

                DWORD outCount = transformFlags & 0xff;

                DWORD matrixType = (inCount << 8) |
                                   (outCount << 4) |
                                   ((transformFlags & D3DTTFF_PROJECTED) != 0);

                D3DMATRIX *pMatrix = &pDevice->m_Transform[D3DTS_TEXTURE0 + stage];

                Push1(pPush, NV097_SET_TEXTURE_MATRIX_ENABLE(stage), TRUE);

                PushCount(pPush + 2,
                          NV097_SET_TEXTURE_MATRIX0(0) + stage*0x40,
                          16);

                FLOAT *pDst = (FLOAT *) (pPush + 3);

                pPush += 19;

                switch (matrixType)
                {
                case 0x220:
                    SetTextureTransformMatrixType220(pDst, pMatrix);
                    break;
                case 0x230:
                    SetTextureTransformMatrixType230(pDst, pMatrix);
                    break;
                case 0x231:
                    SetTextureTransformMatrixType231(pDst, pMatrix);
                    break;
                case 0x241:
                    SetTextureTransformMatrixType241(pDst, pMatrix);
                    break;
                case 0x320:
                    SetTextureTransformMatrixType320(pDst, pMatrix);
                    break;
                case 0x330:
                    SetTextureTransformMatrixType330(pDst, pMatrix);
                    break;
                case 0x331:
                    SetTextureTransformMatrixType331(pDst, pMatrix);
                    break;
                case 0x341:
                    SetTextureTransformMatrixType341(pDst, pMatrix);
                    break;
                default:
                    NODEFAULT("Unhandled texture transform type\n");
                }

                pDevice->EndPush(pPush);
            }
        }
    }
}

// Address: 0x00195BA0
// Status: matching
PPUSH SetLightColors(
    PPUSH pPush,
    CONST Light *pLight,
    DWORD lightNum,
    DWORD colorMaterial)
{
    CDevice *pDevice = g_pDevice;

    DWORD i = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING];
    D3DMATERIAL8 *pMaterial = &pDevice->m_Material;

    PushCount(pPush, NV097_SET_LIGHT_AMBIENT_COLOR(lightNum, 0), 9);

    while (TRUE)
    {
        FLOAT *f = (FLOAT *)pPush;

        if (!(colorMaterial & NV097_SET_COLOR_MATERIAL_AMBIENT))
        {
            *(f + 1) = pMaterial->Ambient.r * pLight->Light8.Ambient.r;
            *(f + 2) = pMaterial->Ambient.g * pLight->Light8.Ambient.g;
            *(f + 3) = pMaterial->Ambient.b * pLight->Light8.Ambient.b;
        }
        else
        {
            *(f + 1) = pLight->Light8.Ambient.r;
            *(f + 2) = pLight->Light8.Ambient.g;
            *(f + 3) = pLight->Light8.Ambient.b;
        }

        if (!(colorMaterial & NV097_SET_COLOR_MATERIAL_DIFFUSE))
        {
            *(f + 4) = pMaterial->Diffuse.r * pLight->Light8.Diffuse.r;
            *(f + 5) = pMaterial->Diffuse.g * pLight->Light8.Diffuse.g;
            *(f + 6) = pMaterial->Diffuse.b * pLight->Light8.Diffuse.b;
        }
        else
        {
            *(f + 4) = pLight->Light8.Diffuse.r;
            *(f + 5) = pLight->Light8.Diffuse.g;
            *(f + 6) = pLight->Light8.Diffuse.b;
        }

        if (!(colorMaterial & NV097_SET_COLOR_MATERIAL_SPECULAR))
        {
            *(f + 7) = pMaterial->Specular.r * pLight->Light8.Specular.r;
            *(f + 8) = pMaterial->Specular.g * pLight->Light8.Specular.g;
            *(f + 9) = pMaterial->Specular.b * pLight->Light8.Specular.b;
        }
        else
        {
            *(f + 7) = pLight->Light8.Specular.r;
            *(f + 8) = pLight->Light8.Specular.g;
            *(f + 9) = pLight->Light8.Specular.b;
        }

        pPush += 10;

        if (i-- == 0)
            return pPush;

        PushCount(pPush, NV097_SET_BACK_LIGHT_AMBIENT_COLOR(lightNum, 0), 9);

        colorMaterial >>= 8;
        pMaterial = &pDevice->m_BackMaterial;
    }
}

// Address: 0x00195CA0
// Status: matching
// Pushes the scene ambient color and the material emission, front and (with two-sided
// lighting) back, as the color material bits select.
PPUSH SetSceneAmbientAndMaterialEmission(
    PPUSH pPush,
    DWORD colorMaterial)
{
    FLOAT emissiveR;
    FLOAT emissiveG;
    FLOAT emissiveB;

    CDevice *pDevice = g_pDevice;

    DWORD i = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING];
    DWORD ambient = D3D__RenderState[D3DRS_AMBIENT];
    D3DMATERIAL8 *pMaterial = &pDevice->m_Material;

    PushCount(pPush, NV097_SET_SCENE_AMBIENT_COLOR(0), 3);
    PushCount(pPush + 4, NV097_SET_MATERIAL_EMISSION(0), 3);
    PushCount(pPush + 8, NV097_SET_MATERIAL_ALPHA, 1);

    while (TRUE)
    {
        FLOAT ambientR = D3DVAL(RGBA_GETRED(ambient)) / 255.0f;
        FLOAT ambientG = D3DVAL(RGBA_GETGREEN(ambient)) / 255.0f;
        FLOAT ambientB = D3DVAL(RGBA_GETBLUE(ambient)) / 255.0f;

        // In kelvin, the color is initialized to SCENE_AMBIENT, C0, or C1.
        // This is followed by an optional accumulation of C0 or C1 times
        // MATERIAL_EMISSION.  Both are controlled by the color material
        // bits, which determine the values we initialize SCENE_AMBIENT and
        // MATERIAL_EMISSION to.

        if (colorMaterial & NV097_SET_COLOR_MATERIAL_AMBIENT)
        {
            // Ambient is being pulled from the vertex.

            emissiveR = ambientR;
            emissiveG = ambientG;
            emissiveB = ambientB;

            ambientR = pMaterial->Emissive.r;
            ambientG = pMaterial->Emissive.g;
            ambientB = pMaterial->Emissive.b;
        }
        else if (colorMaterial & NV097_SET_COLOR_MATERIAL_EMISSIVE)
        {
            // Emissive is being pulled from the vertex, and ambient is not.

            ambientR = ambientR * pMaterial->Ambient.r;
            ambientG = ambientG * pMaterial->Ambient.g;
            ambientB = ambientB * pMaterial->Ambient.b;

            emissiveR = 1.0f;
            emissiveG = 1.0f;
            emissiveB = 1.0f;
        }
        else
        {
            // Neither ambient nor emissive is being pulled from the vertex.

            ambientR = (ambientR * pMaterial->Ambient.r) + pMaterial->Emissive.r;
            ambientG = (ambientG * pMaterial->Ambient.g) + pMaterial->Emissive.g;
            ambientB = (ambientB * pMaterial->Ambient.b) + pMaterial->Emissive.b;

            emissiveR = 0.0f;
            emissiveG = 0.0f;
            emissiveB = 0.0f;
        }

        *((FLOAT *)pPush + 1) = ambientR;
        *((FLOAT *)pPush + 2) = ambientG;
        *((FLOAT *)pPush + 3) = ambientB;

        *((FLOAT *)pPush + 5) = emissiveR;
        *((FLOAT *)pPush + 6) = emissiveG;
        *((FLOAT *)pPush + 7) = emissiveB;

        *((FLOAT *)pPush + 9) = pMaterial->Diffuse.a;

        pPush += 10;
        if (i-- == 0)
            return pPush;

        // Set up for the second pass, this time handling the back components.

        colorMaterial >>= 8;

        ambient = D3D__RenderState[D3DRS_BACKAMBIENT];
        pMaterial = &pDevice->m_BackMaterial;

        PushCount(pPush, NV097_SET_BACK_SCENE_AMBIENT_COLOR(0), 3);
        PushCount(pPush + 4, NV097_SET_BACK_MATERIAL_EMISSION(0), 3);
        PushCount(pPush + 8, NV097_SET_BACK_MATERIAL_ALPHA, 1);
    }
}

// Address: 0x00195E40
// Status: matching
PPUSH SetSpecularParameters(
    PPUSH pPush)
{
    FLOAT L, M, N, L1, M1, N1;

    CDevice *pDevice = g_pDevice;

    DWORD i = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING];
    FLOAT power = pDevice->m_Material.Power;

    PushCount(pPush, NV097_SET_SPECULAR_PARAMS(0), 6);

    while (TRUE)
    {
        Explut(power, &L, &M);
        N = 1.0f + L - M;
        Explut(0.5f * power, &L1, &M1);
        N1 = 1.0f + L1 - M1;
        *((FLOAT *)pPush + 1) = L;
        *((FLOAT *)pPush + 2) = M;
        *((FLOAT *)pPush + 3) = N;
        *((FLOAT *)pPush + 4) = L1;
        *((FLOAT *)pPush + 5) = M1;
        *((FLOAT *)pPush + 6) = N1;

        pPush += 7;
        if (i-- == 0)
            return pPush;

        power = pDevice->m_BackMaterial.Power;

        PushCount(pPush, NV097_SET_BACK_SPECULAR_PARAMS(0), 6);
    }
}

// Dirty flags handled by SetState.
#define SET_STATE_FLAGS 0x3fffff8f

// Address: 0x001964A0
// Status: matching
// Flushes any lazily pending render states and texture stage states.
// Corresponds to nvSetKelvinState; must be called before any rendering.
void WINAPI SetState()
{
    CDevice *pDevice = g_pDevice;
    DWORD dirtyFlags = D3D__DirtyFlags;

    if (dirtyFlags & D3DDIRTYFLAG_POINTPARAMS)
        LazySetPointParams(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_SHADER_STAGE_PROGRAM)
        LazySetShaderStageProgram(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_COMBINERS)
        LazySetCombiners(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_TEXTURE_STATE)
        LazySetTextureState(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_SPECFOG_COMBINER)
        LazySetSpecFogCombiner(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_TEXTURE_TRANSFORM)
        LazySetTextureTransform(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_LIGHTS)
        LazySetLights(pDevice);

    if (dirtyFlags & D3DDIRTYFLAG_TRANSFORM)
        LazySetTransform(pDevice);

    // Clear the dirty flags for any state we just set.

    D3D__DirtyFlags = dirtyFlags & ~SET_STATE_FLAGS;
}

// Address: 0x00196520
// Status: matching
// Does the required setup for rendering calls that use vertex buffers.
// IndexBase is 0 when called from DrawPrimitive and pDevice->m_IndexBase
// when called from DrawIndexedPrimitive.
void CDevice::SetStateVB(
    DWORD IndexBase)
{
    DWORD i;
    PPUSH pPush;
    BYTE *pSlotMapping;
    VertexShader *pVertexShader;
    CDevice *pDevice = this;

    DWORD dirtyFlags = D3D__DirtyFlags;

    // Clear the dirty flags for any state we are about to set here.

    D3D__DirtyFlags = dirtyFlags & ~(D3DDIRTYFLAG_VERTEXFORMAT_VB |
                                     D3DDIRTYFLAG_VERTEXFORMAT_OFFSETS);

    if (dirtyFlags & SET_STATE_FLAGS)
        SetState();

    // If SetVertexShaderInput was last called, we are already done.

    if (!(dirtyFlags & D3DDIRTYFLAG_DIRECT_INPUT) &&
         ((dirtyFlags & D3DDIRTYFLAG_VERTEXFORMAT_OFFSETS) ||
          (pDevice->m_CachedIndexBase != IndexBase)))
    {
        pDevice->m_CachedIndexBase = IndexBase;

        pVertexShader = pDevice->m_pVertexShader;

        pSlotMapping = &g_SlotMapping[pVertexShader->Flags & VERTEXSHADER_PROGRAM];

        pPush = pDevice->StartPush();

        if (dirtyFlags & D3DDIRTYFLAG_VERTEXFORMAT_VB)
        {
            PushCount(pPush++, NV097_SET_VERTEX_DATA_ARRAY_FORMAT(0), 16);

            for (i = 0; i < 16; i++)
            {
                DWORD slot = (DWORD) pSlotMapping[i];

                *pPush++ = pVertexShader->Slot[slot].SizeAndType
                    + (D3D::g_Stream[pVertexShader->Slot[slot].StreamIndex].Stride << 8);
            }
        }

        if (IndexBase == 0)
        {
            for (i = 0; i < 16; i++)
            {
                DWORD slot = pSlotMapping[i];

                if (pVertexShader->Slot[slot].SizeAndType != SIZEANDTYPE_DISABLED)
                {
                    D3D::Stream *pStream = &D3D::g_Stream[pVertexShader->Slot[slot].StreamIndex];

                    if (pStream->pVertexBuffer != NULL)
                    {
                        DWORD offset = pStream->pVertexBuffer->Data
                                     + pVertexShader->Slot[slot].Offset
                                     + pStream->Offset;

                        Push1(pPush, NV097_SET_VERTEX_DATA_ARRAY_OFFSET(i), offset);
                        pPush += 2;
                    }
                }
            }
        }
        else
        {
            for (i = 0; i < 16; i++)
            {
                DWORD slot = pSlotMapping[i];

                if (pVertexShader->Slot[slot].SizeAndType != SIZEANDTYPE_DISABLED)
                {
                    D3D::Stream *pStream = &D3D::g_Stream[pVertexShader->Slot[slot].StreamIndex];

                    if (pStream->pVertexBuffer != NULL)
                    {
                        DWORD offset = pStream->pVertexBuffer->Data
                                     + pVertexShader->Slot[slot].Offset
                                     + pStream->Offset
                                     + IndexBase * pStream->Stride;

                        Push1(pPush, NV097_SET_VERTEX_DATA_ARRAY_OFFSET(i), offset);
                        pPush += 2;
                    }
                }
            }
        }

        pDevice->EndPush(pPush);
    }
}

// Address: 0x001966C0
// Status: matching
// Does the required setup for UP rendering calls.  The vertex shader
// structure is built for best use by VB calls, so for UP calls the slots
// are converted into a form for inline processing.
void CDevice::SetStateUP()
{
    PPUSH pPush;
    CDevice *pDevice = this;

    if (D3D__DirtyFlags & SET_STATE_FLAGS)
        SetState();

    if (D3D__DirtyFlags & D3DDIRTYFLAG_VERTEXFORMAT_UP)
    {
        // This routine stomps the strides to zero, so the registers must be
        // reprogrammed if we need to set up for a VB.

        D3D__DirtyFlags |= D3DDIRTYFLAG_VERTEXFORMAT;
        D3D__DirtyFlags &= ~D3DDIRTYFLAG_VERTEXFORMAT_UP;

        VertexShader *pVertexShader = pDevice->m_pVertexShader;

        BYTE *pSlotMapping = &g_SlotMapping[pVertexShader->Flags & VERTEXSHADER_PROGRAM];

        DWORD totalDwords = 0;
        DWORD attributeCount = 0;
        DWORD endOffset = 0;
        DWORD startOffset;

        pPush = pDevice->StartPush();

        PushCount(pPush++, NV097_SET_VERTEX_DATA_ARRAY_FORMAT(0), 16);

        // Go through the slots in order, since that is the order in which
        // they have to be transmitted inline, computing the dword size and
        // delta for each.

        for (DWORD i = 0; i < 16; i++)
        {
            DWORD slot = pSlotMapping[i];
            DWORD sizeAndType = pVertexShader->Slot[slot].SizeAndType;

            *pPush++ = sizeAndType;

            if (sizeAndType != SIZEANDTYPE_DISABLED)
            {
                DWORD bytes = g_UnitsOfElement[(sizeAndType & 0xf0) >> 4]
                            * g_BytesPerUnit[sizeAndType & 0xf];

                // The NV2A requires every attribute to be padded to a DWORD
                // when sent inline.

                DWORD dwords = (bytes + 3) >> 2;
                DWORD offset = pVertexShader->Slot[slot].Offset;

                if (attributeCount == 0)
                {
                    startOffset = offset;
                    pDevice->m_InlineAttributeData[0].UP_Count = dwords;
                    attributeCount++;
                }
                else
                {
                    DWORD delta = offset - endOffset;

                    if (delta == 0)
                    {
                        // The new attribute begins at the end of the old
                        // one, so simply append to the old one.

                        pDevice->m_InlineAttributeData[attributeCount - 1].UP_Count
                            += dwords;
                    }
                    else
                    {
                        pDevice->m_InlineAttributeData[attributeCount - 1].UP_Delta
                            = delta;
                        pDevice->m_InlineAttributeData[attributeCount].UP_Count
                            = dwords;
                        attributeCount++;
                    }
                }

                totalDwords += dwords;
                endOffset = offset + 4*dwords;
            }
        }

        pDevice->EndPush(pPush);

        pDevice->m_InlineAttributeCount = attributeCount;
        pDevice->m_InlineVertexDwords = totalDwords;
        pDevice->m_InlineStartOffset = startOffset;

        // Convert the delta field to the byte offset to jump from the end
        // of the current source attribute to the start of the next one.

        pDevice->m_InlineDelta = startOffset - endOffset;
    }
}

// Address: 0x00195F80
// Status: matching
// Corresponds to nvSetKelvinLights.
void WINAPI LazySetLights(
    CDevice *pDevice)
{
    PPUSH pPush;
    D3DVECTOR pos;
    D3DVECTOR dir;
    D3DVECTOR hv;

    BOOL isSpecularNeeded = (D3D__RenderState[D3DRS_SPECULARENABLE] ||
            (pDevice->m_StateFlags & STATE_COMBINERNEEDSSPECULAR));

    // Disable hardware lighting if the application has disabled it, or we
    // are running a vertex shader program, or we are in passthrough mode.

    if ((pDevice->m_pVertexShader->Flags & (VERTEXSHADER_PROGRAM |
                                            VERTEXSHADER_PASSTHROUGH)) ||
        !(D3D__RenderState[D3DRS_LIGHTING]))
    {
        // Hardware lighting disabled.

        pPush = pDevice->StartPush();

        Push1(pPush, NV097_SET_LIGHTING_ENABLE, FALSE);
        Push1(pPush + 2, NV097_SET_SPECULAR_ENABLE, isSpecularNeeded);

        // SOUT PASSTHROUGH sets the alpha component to 1.0; SEPARATE_SPECULAR_EN
        // is a don't-care.

        Push1(pPush + 4, NV097_SET_LIGHT_CONTROL, 0x00020001);

        BOOL twoSided = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING];

        Push1(pPush + 6, NV097_SET_TWO_SIDE_LIGHT_EN, twoSided);

        pDevice->EndPush(pPush + 8);
    }
    else
    {
        // Hardware lighting is enabled.

        pPush = pDevice->StartPush();

        // SOUT is misnamed, and D3D never lumps specular in with diffuse.

        DWORD control = 0x00000001;

        if (isSpecularNeeded)
        {
            // Use local viewer only if we really need to, since it is slow.

            if ((D3D__RenderState[D3DRS_LOCALVIEWER]) &&
                (pDevice->m_pActiveLights != NULL))
            {
                control |= 0x00010000;
            }

            pPush = SetSpecularParameters(pPush);
        }

        Push1(pPush, NV097_SET_LIGHT_CONTROL, control);
        Push1(pPush + 2, NV097_SET_LIGHTING_ENABLE, TRUE);

        BOOL twoSided = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING];

        Push1(pPush + 4, NV097_SET_TWO_SIDE_LIGHT_EN, twoSided);

        // Always set specular-enable to TRUE in T&L mode, due to Kelvin's
        // perverse specular behavior.

        Push1(pPush + 6, NV097_SET_SPECULAR_ENABLE, TRUE);

        DWORD colorMaterial = GetColorMaterial();

        Push1(pPush + 8, NV097_SET_COLOR_MATERIAL, colorMaterial);

        pPush = SetSceneAmbientAndMaterialEmission((PPUSH)(pPush + 10), colorMaterial);

        // Pack the lights and send them.

        DWORD enableMask = 0;
        DWORD lightNum = 0;
        Light *pLight;

        for (pLight = pDevice->m_pActiveLights;
             pLight != NULL;
             pLight = pLight->pNext)
        {
            pDevice->EndPush(pPush);
            pPush = pDevice->StartPush();

            pPush = SetLightColors(pPush, pLight, lightNum, colorMaterial);

            if (pLight->Light8.Type == D3DLIGHT_DIRECTIONAL)
            {
                enableMask |= (NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_INFINITE << (lightNum << 1));

                // Transform the spotlight direction vector back.

                XformBy4x3(&dir, &pLight->Direction, 0.f,
                           &pDevice->m_Transform[D3DTS_VIEW]);

                NormalizeVector3(&dir);

                AddVectors3(&hv, &dir, &g_EyeDirection);

                NormalizeVector3(&hv);

                Push1f(pPush, NV097_SET_LIGHT_LOCAL_RANGE(lightNum), 1e30f);

                PushCount(pPush + 2,
                           NV097_SET_LIGHT_INFINITE_HALF_VECTOR(lightNum, 0),
                           6);

                *((FLOAT *) pPush + 3) = hv.x;
                *((FLOAT *) pPush + 4) = hv.y;
                *((FLOAT *) pPush + 5) = hv.z;

                // NV097_SET_LIGHT_INFINITE_DIRECTION:

                *((FLOAT *) pPush + 6) = dir.x;
                *((FLOAT *) pPush + 7) = dir.y;
                *((FLOAT *) pPush + 8) = dir.z;

                pPush += 9;
            }
            else // Handle D3DLIGHT_POINT and D3DLIGHT_SPOT lights.
            {
                Push1f(pPush,
                       NV097_SET_LIGHT_LOCAL_RANGE(lightNum),
                       pLight->Light8.Range);

                // The position is not normalized.

                XformBy4x3(&pos, &pLight->Light8.Position, 1.0f,
                           &pDevice->m_Transform[D3DTS_VIEW]);

                PushCount(pPush + 2,
                           NV097_SET_LIGHT_LOCAL_POSITION(lightNum, 0), 6);

                *((FLOAT *) pPush + 3) = pos.x;
                *((FLOAT *) pPush + 4) = pos.y;
                *((FLOAT *) pPush + 5) = pos.z;

                // NV097_SET_LIGHT_LOCAL_ATTENUATION:

                *((FLOAT *) pPush + 6) = pLight->Light8.Attenuation0;
                *((FLOAT *) pPush + 7) = pLight->Light8.Attenuation1;
                *((FLOAT *) pPush + 8) = pLight->Light8.Attenuation2;

                pPush += 9;

                if (pLight->Light8.Type == D3DLIGHT_POINT)
                {
                    enableMask |= (NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_LOCAL << (lightNum << 1));
                }
                else
                {
                    enableMask |= (NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_SPOT << (lightNum << 1));

                    // Transform the spotlight direction vector back.

                    XformBy4x3(&dir, &pLight->Direction, 0.0f,
                               &pDevice->m_Transform[D3DTS_VIEW]);

                    NormalizeVector3(&dir);

                    ScaleVector3(&dir, &dir, pLight->Scale);

                    PushCount(pPush,
                               NV097_SET_LIGHT_SPOT_FALLOFF(lightNum, 0), 7);

                    *((FLOAT *) pPush + 1) = pLight->Falloff_L;
                    *((FLOAT *) pPush + 2) = pLight->Falloff_M;
                    *((FLOAT *) pPush + 3) = pLight->Falloff_N;

                    // NV097_SET_LIGHT_SPOT_DIRECTION:

                    *((FLOAT *) pPush + 4) = dir.x;
                    *((FLOAT *) pPush + 5) = dir.y;
                    *((FLOAT *) pPush + 6) = dir.z;
                    *((FLOAT *) pPush + 7) = pLight->W;

                    pPush += 8;
                }
            }

            // The hardware supports but 8 lights, so cap it there.

            if (++lightNum == 8)
                break;
        }

        // Tell the hardware which lights are active.

        Push1(pPush, NV097_SET_LIGHT_ENABLE_MASK, enableMask);

        pDevice->EndPush(pPush + 2);
    }
}

// Address: 0x001962B0
// Status: matching
// Corresponds to nvSetKelvinTransform.
void WINAPI LazySetTransform(
    CDevice *pDevice)
{
    D3DALIGN D3DMATRIX modelView;
    D3DMATRIX inverseModelView;
    D3DALIGN D3DMATRIX modelViewBlend;
    D3DMATRIX inverseModelViewBlend;
    D3DALIGN D3DMATRIX composite;
    DWORD stride;
    DWORD i;

    // If SetModelView was last called, we are already done.

    if (D3D__DirtyFlags & D3DDIRTYFLAG_DIRECT_MODELVIEW)
        return;

    // Make sure we do not whack the constant registers if we are running a
    // vertex program.

    if (!(pDevice->m_pVertexShader->Flags & (VERTEXSHADER_PROGRAM |
                                             VERTEXSHADER_PASSTHROUGH)))
    {
        PPUSH pPush = pDevice->StartPush();

        // Cheops modelview = D3D world * D3D view.

        MatrixProduct4x4(&modelView,
                         &pDevice->m_Transform[D3DTS_WORLD],
                         &pDevice->m_Transform[D3DTS_VIEW]);

        DumpMatrixTransposed(pPush,
                             D3DPUSH_ENCODE(NV097_SET_MODEL_VIEW_MATRIX0(0), 16),
                             &modelView);

        pPush += 17;

        // Compute the inverse modelview matrix only if lighting or texgen
        // requires it.

        if ((pDevice->m_TexGenInverseNeeded) ||
            (D3D__RenderState[D3DRS_LIGHTING]))
        {
            Inverse4x4(&inverseModelView,
                       &modelView,
                       !D3D__RenderState[D3DRS_NORMALIZENORMALS]);

            PushInverseModelViewMatrix(pPush,
                                       NV097_SET_INVERSE_MODEL_VIEW_MATRIX0(0),
                                       &inverseModelView);

            pPush += 13;
        }

        if (!D3D__RenderState[D3DRS_VERTEXBLEND])
        {
            // Not skinning: compute the composite matrix normally and skip
            // the second set of modelview matrices.

            MatrixProduct4x4(&composite,
                             &modelView,
                             &pDevice->m_ProjectionViewportTransform);

            DumpMatrixTransposed(pPush,
                                 D3DPUSH_ENCODE(NV097_SET_COMPOSITE_MATRIX(0), 16),
                                 &composite);

            pPush += 17;
        }
        else
        {
            // When skinning, the composite matrix does NOT include the
            // modelview matrix.

            DumpMatrixTransposed(pPush,
                                 D3DPUSH_ENCODE(NV097_SET_COMPOSITE_MATRIX(0), 16),
                                 &pDevice->m_ProjectionViewportTransform);

            pPush += 17;

            pDevice->EndPush(pPush);
            pPush = pDevice->StartPush();

            // Compute and send down the second set of modelview matrices.

            for (i = 1; i < 4; i++)
            {
                MatrixProduct4x4(&modelViewBlend,
                                 &pDevice->m_Transform[D3DTS_WORLD + i],
                                 &pDevice->m_Transform[D3DTS_VIEW]);

                stride = NV097_SET_MODEL_VIEW_MATRIX1(0)
                       - NV097_SET_MODEL_VIEW_MATRIX0(0);

                DumpMatrixTransposed(pPush,
                                     D3DPUSH_ENCODE(NV097_SET_MODEL_VIEW_MATRIX0(0) + i * stride, 16),
                                     &modelViewBlend);

                pPush += 17;

                if ((pDevice->m_TexGenInverseNeeded) ||
                    (D3D__RenderState[D3DRS_LIGHTING]))
                {
                    Inverse4x4(&inverseModelViewBlend,
                               &modelViewBlend,
                               !D3D__RenderState[D3DRS_NORMALIZENORMALS]);

                    stride = NV097_SET_INVERSE_MODEL_VIEW_MATRIX1(0)
                           - NV097_SET_INVERSE_MODEL_VIEW_MATRIX0(0);

                    PushInverseModelViewMatrix(
                                    pPush,
                                    NV097_SET_INVERSE_MODEL_VIEW_MATRIX0(0)
                                        + i * stride,
                                    &inverseModelViewBlend);

                    pPush += 13;
                }
            }
        }

        pDevice->EndPush(pPush);
    }
}

} // namespace D3D
