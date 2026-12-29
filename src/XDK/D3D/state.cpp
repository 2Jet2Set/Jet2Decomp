// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Render and texture states. */
#include "precomp.hpp"

#define NUM_COMBINERS 8

namespace D3D {

typedef void (WINAPI *RENDERSTATEFN)(DWORD);
extern CONST RENDERSTATEFN g_ComplexRenderStateFunctionTable[];

// Sets the NV097_SET_OCCLUDE_ZSTENCIL_EN register.
__forceinline PPUSH CommonSetOccludeZStencilEn(CDevice* pDevice, PPUSH pPush)
{
    DWORD occlude = 0;

    if (D3D__RenderState[D3DRS_STENCILCULLENABLE])
    {
        occlude |= 2;
    }

    if (D3D__RenderState[D3DRS_OCCLUSIONCULLENABLE])
    {
        // Both the NV20 and the NV2A have bugs with Z culling when stencil is
        // on and stencil fails but the mode is not KEEP - they will incorrectly
        // cull out the pixels.

        if ((!D3D__RenderState[D3DRS_STENCILENABLE]) ||
            (D3D__RenderState[D3DRS_STENCILFAIL] == D3DSTENCILOP_KEEP))
        {
            occlude |= 1;
        }
    }

    Push1(pPush, NV097_SET_OCCLUDE_ZSTENCIL_EN, occlude);
    return pPush + 2;
}

// Sets the anti-aliasing control register.
__forceinline void CommonSetAntiAliasingControl(CDevice* pDevice)
{
    // The passthrough program and viewport are dependent upon the
    // D3DRS_MULTISAMPLEANTIALIAS state...

    CommonSetPassthroughProgram(pDevice);

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetViewport(pDevice, pPush);

    Push1(pPush,
          NV097_SET_ANTI_ALIASING_CONTROL,
          (D3D__RenderState[D3DRS_MULTISAMPLEANTIALIAS] & 0xf)
        | (D3D__RenderState[D3DRS_MULTISAMPLEMASK] << 16));

    pDevice->EndPush(pPush + 2);
}

// Address: 0x0018E8A0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_MultiSampleMode(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_MULTISAMPLEMODE] = Value;

    D3DSurface* pRenderTarget = pDevice->m_pRenderTarget;
    if (pRenderTarget == pDevice->m_pFrameBuffer[0])
    {
        D3DDevice_SetRenderTarget(pRenderTarget, pDevice->m_pZBuffer);
    }
}

// Address: 0x0018E8D0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_MultiSampleRenderTargetMode(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_MULTISAMPLERENDERTARGETMODE] = Value;

    D3DSurface* pRenderTarget = pDevice->m_pRenderTarget;
    if (pRenderTarget != pDevice->m_pFrameBuffer[0])
    {
        D3DDevice_SetRenderTarget(pRenderTarget, pDevice->m_pZBuffer);
    }
}

// Address: 0x0018E900
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_PSTextureModes(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    // Make adjustments to texture modes based on current textures

    pDevice->m_PSShaderStageProgram = Value;
    D3D__DirtyFlags |= D3DDIRTYFLAG_SHADER_STAGE_PROGRAM;
    D3D__RenderState[D3DRS_PSTEXTUREMODES] = Value;
}

// Address: 0x0018E930
// Status: matching
extern "C"
__declspec(naked) void D3DFASTCALL D3DDevice_SetRenderState_Simple(
    DWORD Method, // Already encoded with one-dword count
    DWORD Value)
{
    _asm
    {
        ; ecx = Method
        ; edx = Value

    Simple_Start:
        mov     eax, g_Device.m_Pusher.m_pPut
        add     eax, 8
        cmp     eax, g_Device.m_Pusher.m_pThreshold
        jae     Simple_MakeSpace
        mov     [g_Device.m_Pusher.m_pPut], eax
        mov     [eax-8], ecx
        mov     [eax-4], edx
        ret

    Simple_MakeSpace:
        push    edx
        push    ecx
        call    MakeSpace
        pop     ecx
        pop     edx
        jmp     Simple_Start
    }
}

// Address: 0x0018E960
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderStateNotInline(
    LONG State,
    DWORD Value)
{
    if (State < D3DRS_SIMPLE_MAX)
    {
        D3DDevice_SetRenderState_Simple(D3DSIMPLERENDERSTATEENCODE[State], Value);

        D3D__RenderState[State] = Value;
    }
    else if (State < D3DRS_DEFERRED_MAX)
    {
        D3D__DirtyFlags |= D3DDIRTYFROMRENDERSTATE[State - D3DRS_SIMPLE_MAX];
        D3D__RenderState[State] = Value;
    }
    else
    {
        g_ComplexRenderStateFunctionTable[State - D3DRS_DEFERRED_MAX](Value);
    }
}

// Recomputes the cached projection * viewport transform.
// Address: 0x0018E9C0
// Status: matching
void WINAPI UpdateProjectionViewportTransform()
{
    __declspec(align(16)) D3DMATRIX viewportTransform;
    float fm11, fm22, fm33, fm41, fm42, fm43, fm44;

    CDevice* pDevice = g_pDevice;

    // This is based on clipX = -1.0, clipY = 1.0

    fm11 = 0.5f * pDevice->m_SuperSampleScaleX * pDevice->m_Viewport.Width;
    fm41 = fm11;

    fm22 = -0.5f * pDevice->m_SuperSampleScaleY * pDevice->m_Viewport.Height;
    fm42 = -fm22;

    fm33 = pDevice->m_ZScale * (pDevice->m_Viewport.MaxZ -
                                pDevice->m_Viewport.MinZ);
    fm43 = pDevice->m_ZScale * pDevice->m_Viewport.MinZ;

    if (D3D__RenderState[D3DRS_ZENABLE] == D3DZB_USEW)
    {
        // We are doing w-buffering - scale w to optimize use of buffer:

        fm44 = pDevice->m_ZScale * pDevice->m_InverseWFar;

        // Scale x, y, and z similarly to negate the effect of dividing
        // through by a scaled w:

        fm11 *= fm44;  fm22 *= fm44;  fm33 *= fm44;
        fm41 *= fm44;  fm42 *= fm44;  fm43 *= fm44;
    }
    else
    {
        fm44 = 1.0f;
    }

    memset(&viewportTransform, 0, sizeof(viewportTransform));

    viewportTransform._11 = fm11;
    viewportTransform._22 = fm22;
    viewportTransform._33 = fm33;
    viewportTransform._41 = fm41;
    viewportTransform._42 = fm42;
    viewportTransform._43 = fm43;
    viewportTransform._44 = fm44;

    // Update our cached transform:

    D3D::MatrixProduct4x4(&pDevice->m_ProjectionViewportTransform,
                          &pDevice->m_Transform[D3DTS_PROJECTION],
                          &viewportTransform);

    // The transform stuff is naturally dependent upon our cached transform:

    D3D__DirtyFlags |= D3DDIRTYFLAG_TRANSFORM;
}

// Address: 0x0018EB00
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_EdgeAntiAlias(
    DWORD Value)
{
    COUNT_API(API_D3DDEVICE_SETRENDERSTATE_EDGEANTIALIAS);

    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    // Note that we don't do PointSmoothEnable because that's truly
    // PointSpritesEnable, which is done via D3DRS_POINTSPRITEENABLE.

    Push2(pPush, NV097_SET_LINE_SMOOTH_ENABLE,

          // NV097_SET_LINE_SMOOTH_ENABLE:

          Value,

          // NV097_SET_POLY_SMOOTH_ENABLE:

          Value);

    pDevice->EndPush(pPush + 3);

    D3D__RenderState[D3DRS_EDGEANTIALIAS] = Value;
}

// Address: 0x0018EB40
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_ShadowFunc(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    // Oddly enough, the hardware takes 0-based values for
    // NV097_SET_SHADOW_DEPTH_FUNC:

    Push1(pPush, NV097_SET_SHADOW_DEPTH_FUNC, Value - D3DCMP_NEVER);

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_SHADOWFUNC] = Value;
}

// Address: 0x0018EB80
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_FogColor(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    // Note that this requires a 'SwapRgb' whereas no other color register
    // does (why I don't know)...

    Push1(pPush, NV097_SET_FOG_COLOR, SwapRgb(Value));

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_FOGCOLOR] = Value;
}

// Address: 0x0018EBD0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_CullMode(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    if (Value == D3DCULL_NONE)
    {
        Push1(pPush, NV097_SET_CULL_FACE_ENABLE, FALSE);
        pDevice->EndPush(pPush + 2);
    }
    else
    {
        Push1(pPush, NV097_SET_CULL_FACE_ENABLE, TRUE);

        DWORD cullFace = (Value == D3D__RenderState[D3DRS_FRONTFACE])
                       ? NV097_SET_CULL_FACE_V_FRONT
                       : NV097_SET_CULL_FACE_V_BACK;

        Push1(pPush + 2, NV097_SET_CULL_FACE, cullFace);

        pDevice->EndPush(pPush + 4);
    }

    D3D__RenderState[D3DRS_CULLMODE] = Value;
}

// Address: 0x0018EC40
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_FrontFace(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_FRONT_FACE, Value);

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_FRONTFACE] = Value;

    // Because the hardware sets the cull-mode based on 'front' or 'back',
    // whereas our API does it based on 'clockwise' or 'counterclockwise',
    // we have to reprogram the cull-mode when our definition of 'front'
    // changes:

    D3DDevice_SetRenderState_CullMode(D3D__RenderState[D3DRS_CULLMODE]);
}

// Address: 0x0018EC80
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_NormalizeNormals(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_NORMALIZATION_ENABLE, Value);

    pDevice->EndPush(pPush + 2);

    // Transforms need to know:

    D3D__DirtyFlags |= D3DDIRTYFLAG_TRANSFORM;

    D3D__RenderState[D3DRS_NORMALIZENORMALS] = Value;
}

// Address: 0x0018ECC0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_TextureFactor(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    // Only whack the combiner-factor registers if a pixel shader is not
    // active:

    if (pDevice->m_pPixelShader == NULL)
    {
        PPUSH pPush = pDevice->StartPush();

        // Hit NV097_SET_COMBINER_FACTOR0(0) and NV097_SET_COMBINER_FACTOR1 for
        // all the stages.  The pushes are volatile (xmetal.h PPUSH), which
        // keeps VC7 from turning the fill into rep stosd.

        *pPush++ = D3DPUSH_ENCODE(NV097_SET_COMBINER_FACTOR0(0), 2 * NUM_COMBINERS);

        for (DWORD i = 0; i < 2 * NUM_COMBINERS; i++)
            *pPush++ = Value;

        pDevice->EndPush(pPush);
    }

    D3D__RenderState[D3DRS_TEXTUREFACTOR] = Value;
}

// Address: 0x0018ED20
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_LineWidth(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    // Convert to 6.3:

    DWORD width = Round(Floatify(Value) * pDevice->m_SuperSampleScale * 8.0f);

    // Clamp to 63.875:

    if (width > 0x1ff)
    {
        width = 0x1ff;
    }

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_LINE_WIDTH, width);

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_LINEWIDTH] = Value;
}

// Address: 0x0018ED90
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_Dxt1NoiseEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    // We ignore the noise-enable render state when the render target is
    // 16bpp:

    BOOL noiseEnable = FALSE;

    if (PixelJar::GetBitsPerPixel(pDevice->m_pRenderTarget) == 32)
    {
        noiseEnable = Value;
    }

    // Changing the noise-enable status is extremely expensive, so in a rare
    // departure we actually check to see if the new value is different (in
    // part because this is called for every SetRenderTarget call).

    if (noiseEnable != (pDevice->m_StateFlags & STATE_DXTNOISEENABLE))
    {
        pDevice->m_StateFlags ^= STATE_DXTNOISEENABLE;

        PPUSH pPush = pDevice->StartPush();

        Push1(pPush, NV097_WAIT_FOR_IDLE, 0);

        // NVX_DXT1_NOISE_ENABLE Data stored in NV097_SET_ZSTENCIL_CLEAR_VALUE

        Push1(pPush + 2, NV097_SET_ZSTENCIL_CLEAR_VALUE,
              noiseEnable);

        Push1(pPush + 4,
              NV097_NO_OPERATION,
              NVX_DXT1_NOISE_ENABLE);

        pDevice->EndPush(pPush + 6);
    }

    D3D__RenderState[D3DRS_DXT1NOISEENABLE] = Value;
}

// Address: 0x0018EE10
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_ZBias(
    DWORD Value)
{
    BOOL enable = (Value != 0);
    FLOAT bias = -(FLOAT)Value;
    FLOAT scale = 0.25f * bias;

    D3DDevice_SetRenderStateNotInline(D3DRS_POLYGONOFFSETZSLOPESCALE, Dwordify(scale));
    D3DDevice_SetRenderStateNotInline(D3DRS_POLYGONOFFSETZOFFSET, Dwordify(bias));
    D3DDevice_SetRenderStateNotInline(D3DRS_POINTOFFSETENABLE, enable);
    D3DDevice_SetRenderStateNotInline(D3DRS_WIREFRAMEOFFSETENABLE, enable);
    D3DDevice_SetRenderStateNotInline(D3DRS_SOLIDOFFSETENABLE, enable);

    D3D__RenderState[D3DRS_ZBIAS] = Value;
}

// Address: 0x0018EE90
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_LogicOp(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    if (Value == 0)
    {
        Push1(pPush, NV097_SET_LOGIC_OP_ENABLE, FALSE);
        pPush += 2;
    }
    else
    {
        Push2(pPush, NV097_SET_LOGIC_OP_ENABLE,

              // NV097_SET_LOGIC_OP_ENABLE:

              TRUE,

              // NV097_SET_LOGIC_OP:

              Value);
        pPush += 3;
    }

    pDevice->EndPush(pPush);

    D3D__RenderState[D3DRS_LOGICOP] = Value;
}

// Address: 0x0018EEF0
// Status: matching
extern "C" __forceinline
void WINAPI D3DDevice_SetRenderState_FillMode(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    DWORD backFillMode = D3D__RenderState[D3DRS_TWOSIDEDLIGHTING]
                       ? D3D__RenderState[D3DRS_BACKFILLMODE]
                       : Value;

    // Set both NV097_SET_FRONT_POLYGON_MODE and NV097_SET_BACK_POLYGON_MODE:

    Push2(pPush, NV097_SET_FRONT_POLYGON_MODE, Value, backFillMode);

    pDevice->EndPush(pPush + 3);

    D3D__RenderState[D3DRS_FILLMODE] = Value;
}

// Address: 0x0018EF40
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_BackFillMode(
    DWORD Value)
{
    D3D__RenderState[D3DRS_BACKFILLMODE] = Value;

    D3DDevice_SetRenderState_FillMode(D3D__RenderState[D3DRS_FILLMODE]);
}

// Address: 0x0018EFA0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_TwoSidedLighting(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    // We could D3DDIRTYFLAG_LIGHTS only for the disable case if we actually
    // hit the two-sided enable register here...

    D3D__DirtyFlags |= D3DDIRTYFLAG_LIGHTS;

    D3D__RenderState[D3DRS_TWOSIDEDLIGHTING] = Value;

    // When two-sided lighting is disabled, FILLMODE applies to both the
    // back-sides and front-sides.  So if it changes, we have to update:

    D3DDevice_SetRenderState_FillMode(D3D__RenderState[D3DRS_FILLMODE]);
}

// Address: 0x0018F010
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_VertexBlend(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__DirtyFlags |= D3DDIRTYFLAG_TRANSFORM;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_SKIN_MODE, Value);

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_VERTEXBLEND] = Value;
}

// Texture-stage state setters that need immediate hardware programming.
// Stage state numbers: 12 COLOROP, 22..27 BUMPENV*, 28 TEXCOORDINDEX,
// 29 BORDERCOLOR, 30 COLORKEYCOLOR.
}
namespace D3D {

// Address: 0x0018F060
// Status: matching
extern "C"
VOID WINAPI D3DDevice_SetTextureState_TexCoordIndex(
    DWORD Stage,
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__TextureState[Stage][D3DTSS_TEXCOORDINDEX] = Value;

    // Initialize assuming D3DTSS_TCI_PASSTHRU:

    DWORD needsInverseModelViewState = FALSE;
    DWORD mapToStage = Value;
    DWORD texgenMode = NV097_SET_TEXGEN_S_V_DISABLE;

    PPUSH pPush = pDevice->StartPush();

    // Now specifically handle texgens:

    DWORD texGen = Value & 0xffff0000;

    if (texGen != D3DTSS_TCI_PASSTHRU)
    {
        // Since texgen is enabled, we obviously don't need to read texture
        // coordinates from the vertex buffer for this stage.

        mapToStage = Stage;

        // Stomp the texture coordinate with (0, 0, 0, 1).

        Push1(pPush, NV097_SET_VERTEX_DATA4UB(D3DVSDE_TEXCOORD0 + Stage), 0xff000000);
        pPush += 2;

        switch (texGen)
        {
        case D3DTSS_TCI_CAMERASPACENORMAL:
            needsInverseModelViewState = TRUE;
            texgenMode = NV097_SET_TEXGEN_S_V_NORMAL_MAP;
            break;

        case D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR:
            needsInverseModelViewState = TRUE;
            texgenMode = NV097_SET_TEXGEN_S_V_REFLECTION_MAP;
            break;

        case D3DTSS_TCI_CAMERASPACEPOSITION:
            texgenMode = NV097_SET_TEXGEN_S_V_EYE_LINEAR;
            break;

        case D3DTSS_TCI_OBJECT:
            texgenMode = NV097_SET_TEXGEN_S_V_OBJECT_LINEAR;
            break;

        case D3DTSS_TCI_SPHERE:
            needsInverseModelViewState = TRUE;
            texgenMode = NV097_SET_TEXGEN_S_V_SPHERE_MAP;
            break;

        default:
            __assume(0);
        }
    }

    // Handle the re-mapping of a stage:

    g_SlotMapping[D3DVSDE_TEXCOORD0 + Stage] = D3DVSDE_TEXCOORD0 + (BYTE) mapToStage;

    // Set S, T, and R all to the same mode.  We leave Q disabled:

    pPush[0] = D3DPUSH_ENCODE(NV097_SET_TEXGEN_S(Stage), 3);
    pPush[1] = texgenMode;
    pPush[2] = texgenMode;
    pPush[3] = texgenMode;
    pDevice->EndPush(pPush + 4);

    pDevice->m_TexGenInverseNeeded &= ~(1 << Stage);
    pDevice->m_TexGenInverseNeeded |= (needsInverseModelViewState << Stage);

    // This tests the already updated mask, so the TRANSFORM dirtying is
    // unreachable in practice.

    if (!(pDevice->m_TexGenInverseNeeded) && (needsInverseModelViewState))
    {
        D3D__DirtyFlags |= D3DDIRTYFLAG_TRANSFORM;
    }

    D3D__DirtyFlags |= (D3DDIRTYFLAG_TEXTURE_TRANSFORM |
                        D3DDIRTYFLAG_TEXTURE_STATE |
                        D3DDIRTYFLAG_VERTEXFORMAT);
}

// The lowest value of a bump environment matrix
// Address: 0x0019A224
const float F_MINUS_8 = -8.0f;

// Address: 0x0018F180
// Status: matching
extern "C"
VOID WINAPI D3DDevice_SetTextureState_BumpEnv(
    DWORD Stage,
    DWORD Type,
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    if (DBG_CHECK(TRUE))
    {
        if ((Floatify(Value) < F_MINUS_8) || (Floatify(Value) >= 8.0f))
        {
            DPF_ERR("Invalid bump environment matrix value");
        }
    }

    // D3D uses the i'th texture stage to express the bump map data, where
    // the environment is in the next stage.  NV20 uses the i+1'th stage,
    // so have to add one to the D3D stage when programming the hardware.
    //
    // But when a pixel shader is active, it maps directly.

    DWORD textureUnit = (pDevice->m_pPixelShader != NULL) ? Stage : Stage + 1;

    // Only texture units 1, 2, and 3 can be programmed:

    if (textureUnit & 3)
    {
        PPUSH pPush = pDevice->StartPush();

        Push1(pPush,
              NV097_SET_TEXTURE_SET_BUMP_ENV_MAT00(textureUnit)
                    + 4 * (Type - D3DTSS_BUMPENVMAT00),
              Value);

        pDevice->EndPush(pPush + 2);
    }

    D3D__TextureState[Stage][Type] = Value;
}

// Address: 0x0018F1F0
// Status: matching
extern "C"
VOID WINAPI D3DDevice_SetTextureState_BorderColor(
    DWORD Stage,
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_TEXTURE_BORDER_COLOR(Stage), Value);

    pDevice->EndPush(pPush + 2);

    D3D__TextureState[Stage][D3DTSS_BORDERCOLOR] = Value;
}

// Address: 0x0018F230
// Status: matching
extern "C"
VOID WINAPI D3DDevice_SetTextureState_ColorKeyColor(
    DWORD Stage,
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_COLOR_KEY_COLOR(Stage), Value);

    pDevice->EndPush(pPush + 2);

    D3D__TextureState[Stage][D3DTSS_COLORKEYCOLOR] = Value;
}

// Address: 0x0018F270
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTextureStageStateNotInline(
    DWORD Stage,
    LONG Type,
    DWORD Value)
{
    if (Type < D3DTSS_DEFERRED_TEXTURE_STATE_MAX)
    {
        D3D__DirtyFlags |= (D3DDIRTYFLAG_TEXTURE_STATE_0 << Stage);
        D3D__TextureState[Stage][Type] = Value;
    }
    else if (Type == D3DTSS_COLOROP)
    {
        // Only D3DTOP_BUMPENVMAP and D3DTOP_BUMPENVMAPLUMINANCE require the
        // sign flags and shader program to be recomputed:

        D3D__DirtyFlags |= (Value < D3DTOP_BUMPENVMAP)
                         ? (D3DDIRTYFLAG_COMBINERS)
                         : (D3DDIRTYFLAG_COMBINERS |
                            D3DDIRTYFLAG_SHADER_STAGE_PROGRAM |
                            D3DDIRTYFLAG_TEXTURE_STATE);

        D3D__TextureState[Stage][Type] = Value;
    }
    else if (Type < D3DTSS_DEFERRED_MAX)
    {
        D3D__DirtyFlags |= D3DDIRTYFROMTEXTURESTATE[Type];
        D3D__TextureState[Stage][Type] = Value;
    }
    else if (Type == D3DTSS_TEXCOORDINDEX)
    {
        D3DDevice_SetTextureState_TexCoordIndex(Stage, Value);
    }
    else if (Type == D3DTSS_BORDERCOLOR)
    {
        D3DDevice_SetTextureState_BorderColor(Stage, Value);
    }
    else if (Type == D3DTSS_COLORKEYCOLOR)
    {
        D3DDevice_SetTextureState_ColorKeyColor(Stage, Value);
    }
    else if ((Type >= D3DTSS_BUMPENVMAT00) && (Type <= D3DTSS_BUMPENVLOFFSET))
    {
        D3DDevice_SetTextureState_BumpEnv(Stage, Type, Value);
    }
}

// For the bump-env registers, what stages map to what texture units changes
// depending on whether a pixel shader is active or not.  We always
// reprogram all the bump-env registers when switching in or out of a pixel
// shader.
// Address: 0x0018F360
// Status: matching
PPUSH D3DFASTCALL CommonSetTextureBumpEnv(
    CDevice* pDevice,
    PPUSH pPush)
{
    DWORD stage = (pDevice->m_pPixelShader == NULL) ? 0 : 1;

    for (DWORD unit = 1; unit <= 3; unit++)
    {
        PushCount(pPush, NV097_SET_TEXTURE_SET_BUMP_ENV_MAT00(unit), 6);

        memcpy((void*) (pPush + 1),
               &D3D__TextureState[stage][D3DTSS_BUMPENVMAT00],
               6 * sizeof(DWORD));

        pPush += 7;
        stage++;
    }

    return pPush;
}

// Sets the NV097_SET_VIEWPORT_OFFSET(0), NV097_SET_VIEWPORT_SCALE(0), and
// NV097_SET_CLIP_MIN registers as appropriate for the current state.
// Address: 0x0018F3B0
// Status: matching
PPUSH D3DFASTCALL CommonSetViewport(
    CDevice* pDevice,
    PPUSH pPush)
{
    FLOAT clipNear;
    FLOAT clipFar;

    FLOAT xViewport = pDevice->m_Viewport.X * pDevice->m_SuperSampleScaleX
                    + pDevice->m_ScreenSpaceOffsetX;
    FLOAT yViewport = pDevice->m_Viewport.Y * pDevice->m_SuperSampleScaleY
                    + pDevice->m_ScreenSpaceOffsetY;

    // Adjust for the implicit 0.5 offset that the hardware multisampling
    // applies:

    if ((pDevice->m_StateFlags & STATE_MULTISAMPLING) &&
        (D3D__RenderState[D3DRS_MULTISAMPLEANTIALIAS]))
    {
        xViewport -= 0.5f;
        yViewport -= 0.5f;
    }

    if (pDevice->m_pVertexShader->Flags & (VERTEXSHADER_PASSTHROUGH |
                                           VERTEXSHADER_PROGRAM))
    {
        // Programmable vertex shader case.  Set the magic '-38' and
        // '-37' constant registers:

        if (!(pDevice->m_StateFlags & STATE_NORESERVEDCONSTANTS))
        {
            FLOAT fm11 = 0.5f * pDevice->m_Viewport.Width
                              * pDevice->m_SuperSampleScaleX;
            FLOAT fm41 = fm11;
            FLOAT fm22 = -0.5f * pDevice->m_Viewport.Height
                               * pDevice->m_SuperSampleScaleY;
            FLOAT fm42 = -fm22;
            FLOAT fm33 = pDevice->m_ZScale * (pDevice->m_Viewport.MaxZ -
                                              pDevice->m_Viewport.MinZ);
            FLOAT fm43 = pDevice->m_ZScale * (pDevice->m_Viewport.MinZ);

            Push4f(pPush,
                   NV097_SET_VIEWPORT_OFFSET(0),
                   fm41 + xViewport,
                   fm42 + yViewport,
                   fm43,
                   0.0f);

            Push4f(pPush + 5,
                   NV097_SET_VIEWPORT_SCALE(0),
                   fm11,
                   fm22,
                   fm33,
                   0.0f);

            pPush += 10;
        }

        clipNear = 0.0f;
        clipFar = pDevice->m_ZScale;
    }
    else
    {
        // Fixed-function-pipeline case:

        Push4f(pPush,
               NV097_SET_VIEWPORT_OFFSET(0),
               xViewport,
               yViewport,
               0.0f,
               0.0f);

        pPush += 5;

        if (D3D__RenderState[D3DRS_ZENABLE] == D3DZB_USEW)
        {
            clipNear = pDevice->m_ZScale * pDevice->m_WNear * pDevice->m_InverseWFar;
            clipFar = pDevice->m_ZScale;
        }
        else
        {
            clipNear = pDevice->m_ZScale * pDevice->m_Viewport.MinZ;
            clipFar = pDevice->m_ZScale * pDevice->m_Viewport.MaxZ;
        }
    }

    Push2f(pPush, NV097_SET_CLIP_MIN, clipNear, clipFar);

    return pPush + 3;
}

// Address: 0x0018F590
// Status: matching
PPUSH D3DFASTCALL CommonSetControl0(
    CDevice* pDevice,
    PPUSH pPush)
{
    DWORD control0 = 0x00100001;

    if (D3D__RenderState[D3DRS_YUVENABLE])
    {
        control0 |= 0x10000000;
    }

    if (D3D__RenderState[D3DRS_ZENABLE] == D3DZB_USEW)
    {
        control0 |= 0x00010000;
    }

    if (pDevice->m_pZBuffer)
    {
        D3DFORMAT Format = PixelJar::GetFormat(pDevice->m_pZBuffer);

        if (Format == D3DFMT_F16
            || Format == D3DFMT_F24S8
            || Format == D3DFMT_LIN_F16
            || Format == D3DFMT_LIN_F24S8)
        {
            control0 |= 0x00001000;
        }
    }

    Push1(pPush, NV097_SET_CONTROL0, control0);

    return pPush + 2;
}

// Sets the Z-cull debug registers; shadows are kept in the miniport.
// Address: 0x0018F5F0
// Status: matching
void D3DFASTCALL CommonSetDebugRegisters()
{
    CDevice* pDevice = g_pDevice;

    // Debug register 5:

    pDevice->m_Miniport.m_DebugRegister[5] &= ~0x8;

    if (D3D__RenderState[D3DRS_DONOTCULLUNCOMPRESSED])
    {
        pDevice->m_Miniport.m_DebugRegister[5] |= 0x8;
    }

    // Debug register 6:

    pDevice->m_Miniport.m_DebugRegister[6] &= ~(0x00100000 | 0x18000000);

    if (D3D__RenderState[D3DRS_ROPZCMPALWAYSREAD])
    {
        pDevice->m_Miniport.m_DebugRegister[6] |= 0x00100000;
    }

    if (D3D__RenderState[D3DRS_ROPZREAD])
    {
        pDevice->m_Miniport.m_DebugRegister[6] |= 0x08000000;
    }

    // Set the state, synchronized to the push-buffer:

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_WAIT_FOR_IDLE, 0);

    Push2(pPush + 2, NV097_SET_ZSTENCIL_CLEAR_VALUE,
          NV_PGRAPH_DEBUG_5,
          pDevice->m_Miniport.m_DebugRegister[5]);

    Push1(pPush + 5, NV097_NO_OPERATION,
        NVX_WRITE_REGISTER_VALUE);

    Push2(pPush + 7, NV097_SET_ZSTENCIL_CLEAR_VALUE,
          NV_PGRAPH_DEBUG_6,
          pDevice->m_Miniport.m_DebugRegister[6]);

    Push1(pPush + 10, NV097_NO_OPERATION,
        NVX_WRITE_REGISTER_VALUE);

    pDevice->EndPush(pPush + 12);
}

// Address: 0x0018F6C0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_ZEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush,
          NV097_SET_DEPTH_TEST_ENABLE,
          ((Value != 0) && (pDevice->m_pZBuffer != NULL)));

    if (Value == D3DZB_USEW)
    {
        Push1(pPush + 2, NV097_SET_ZMIN_MAX_CONTROL, 0);
    }
    else
    {
        Push1(pPush + 2, NV097_SET_ZMIN_MAX_CONTROL, 1);
    }

    pDevice->EndPush(pPush + 4);

    DWORD oldValue = D3D__RenderState[D3DRS_ZENABLE];

    D3D__RenderState[D3DRS_ZENABLE] = Value;

    // When transitioning to or from w-buffering mode, we have to do
    // a bunch of extra junk:

    if ((oldValue == D3DZB_USEW) || (Value == D3DZB_USEW))
    {
        UpdateProjectionViewportTransform();

        CommonSetPassthroughProgram(pDevice);

        PPUSH pPush = pDevice->StartPush();

        pPush = CommonSetControl0(pDevice, pPush);

        pPush = CommonSetViewport(pDevice, pPush);

        pDevice->EndPush(pPush);
    }
}

// Address: 0x0018F760
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_StencilEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetOccludeZStencilEn(pDevice, pPush);

    Push1(pPush,
          NV097_SET_STENCIL_TEST_ENABLE,
          (Value && (pDevice->m_pZBuffer != NULL)));

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_STENCILENABLE] = Value;
}

// Address: 0x0018F7F0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_StencilFail(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetOccludeZStencilEn(pDevice, pPush);

    Push1(pPush, NV097_SET_STENCIL_OP_FAIL, Value);

    pDevice->EndPush(pPush + 2);

    D3D__RenderState[D3DRS_STENCILFAIL] = Value;
}

// Address: 0x0018F860
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_YuvEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_YUVENABLE] = Value;

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetControl0(pDevice, pPush);

    pDevice->EndPush(pPush);
}

// Address: 0x0018F890
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_OcclusionCullEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_OCCLUSIONCULLENABLE] = Value;

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetOccludeZStencilEn(pDevice, pPush);

    pDevice->EndPush(pPush);
}

// Address: 0x0018F900
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_StencilCullEnable(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_STENCILCULLENABLE] = Value;

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetOccludeZStencilEn(pDevice, pPush);

    pDevice->EndPush(pPush);
}

// Address: 0x0018F970
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_RopZCmpAlwaysRead(
    DWORD Value)
{
    D3D__RenderState[D3DRS_ROPZCMPALWAYSREAD] = Value;

    CommonSetDebugRegisters();
}

// Address: 0x0018F990
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_RopZRead(
    DWORD Value)
{
    D3D__RenderState[D3DRS_ROPZREAD] = Value;

    CommonSetDebugRegisters();
}

// Address: 0x0018F9B0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_DoNotCullUncompressed(
    DWORD Value)
{
    D3D__RenderState[D3DRS_DONOTCULLUNCOMPRESSED] = Value;

    CommonSetDebugRegisters();
}

// Address: 0x0018F9D0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_MultiSampleAntiAlias(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_MULTISAMPLEANTIALIAS] = Value;

    CommonSetAntiAliasingControl(pDevice);
}

// Address: 0x0018FA30
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderState_MultiSampleMask(
    DWORD Value)
{
    CDevice* pDevice = g_pDevice;

    D3D__RenderState[D3DRS_MULTISAMPLEMASK] = Value;

    CommonSetAntiAliasingControl(pDevice);
}

// Address: 0x0022E554
BYTE g_SlotMapping[] =
{
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};

// Render states from D3DRS_DEFERRED_MAX up are handled by one function each.
D3DCONST RENDERSTATEFN g_ComplexRenderStateFunctionTable[] =
{
    D3DDevice_SetRenderState_PSTextureModes,            // D3DRS_PSTEXTUREMODES
    D3DDevice_SetRenderState_VertexBlend,               // D3DRS_VERTEXBLEND
    D3DDevice_SetRenderState_FogColor,                  // D3DRS_FOGCOLOR
    D3DDevice_SetRenderState_FillMode,                  // D3DRS_FILLMODE
    D3DDevice_SetRenderState_BackFillMode,              // D3DRS_BACKFILLMODE
    D3DDevice_SetRenderState_TwoSidedLighting,          // D3DRS_TWOSIDEDLIGHTING
    D3DDevice_SetRenderState_NormalizeNormals,          // D3DRS_NORMALIZENORMALS
    D3DDevice_SetRenderState_ZEnable,                   // D3DRS_ZENABLE
    D3DDevice_SetRenderState_StencilEnable,             // D3DRS_STENCILENABLE
    D3DDevice_SetRenderState_StencilFail,               // D3DRS_STENCILFAIL
    D3DDevice_SetRenderState_FrontFace,                 // D3DRS_FRONTFACE
    D3DDevice_SetRenderState_CullMode,                  // D3DRS_CULLMODE
    D3DDevice_SetRenderState_TextureFactor,             // D3DRS_TEXTUREFACTOR
    D3DDevice_SetRenderState_ZBias,                     // D3DRS_ZBIAS
    D3DDevice_SetRenderState_LogicOp,                   // D3DRS_LOGICOP
    D3DDevice_SetRenderState_EdgeAntiAlias,             // D3DRS_EDGEANTIALIAS
    D3DDevice_SetRenderState_MultiSampleAntiAlias,      // D3DRS_MULTISAMPLEANTIALIAS
    D3DDevice_SetRenderState_MultiSampleMask,           // D3DRS_MULTISAMPLEMASK
    D3DDevice_SetRenderState_MultiSampleMode,           // D3DRS_MULTISAMPLEMODE
    D3DDevice_SetRenderState_MultiSampleRenderTargetMode, // D3DRS_MULTISAMPLERENDERTARGETMODE
    D3DDevice_SetRenderState_ShadowFunc,                // D3DRS_SHADOWFUNC
    D3DDevice_SetRenderState_LineWidth,                 // D3DRS_LINEWIDTH
    D3DDevice_SetRenderState_Dxt1NoiseEnable,           // D3DRS_DXT1NOISEENABLE
    D3DDevice_SetRenderState_YuvEnable,                 // D3DRS_YUVENABLE
    D3DDevice_SetRenderState_OcclusionCullEnable,       // D3DRS_OCCLUSIONCULLENABLE
    D3DDevice_SetRenderState_StencilCullEnable,         // D3DRS_STENCILCULLENABLE
    D3DDevice_SetRenderState_RopZCmpAlwaysRead,         // D3DRS_ROPZCMPALWAYSREAD
    D3DDevice_SetRenderState_RopZRead,                  // D3DRS_ROPZREAD
    D3DDevice_SetRenderState_DoNotCullUncompressed,     // D3DRS_DONOTCULLUNCOMPRESSED
};

}
