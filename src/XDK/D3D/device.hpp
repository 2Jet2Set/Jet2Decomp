/* The device: everything the driver keeps between calls. */
#ifndef D3D_DEVICE_HPP
#define D3D_DEVICE_HPP

// m_StateFlags
#define STATE_DXTNOISEENABLE            0x00000001
#define STATE_FOGSOURCEZ                0x00000002
#define STATE_RECORDPUSHBUFFER          0x00000004
#define STATE_PUREDEVICE                0x00000010
#define STATE_COMBINERNEEDSSPECULAR     0x00000040
#define STATE_FLIPSTALLPENDING          0x00000100
#define STATE_NORESERVEDCONSTANTS       0x00000200
#define STATE_BEGINENDBRACKET           0x00000800
#define STATE_SEGMENTFENCEPENDING       0x00001000
#define STATE_NULLHARDWARE              0x00002000
#define STATE_COPYSWAP                  0x00004000
#define STATE_MULTISAMPLING             0x00008000

// VertexShader::Flags
#define VERTEXSHADER_WRITE              0x00000001
#define VERTEXSHADER_PASSTHROUGH        0x00000002
#define VERTEXSHADER_STATE              0x00000008
#define VERTEXSHADER_PROGRAM            0x00000010
#define VERTEXSHADER_HASDIFFUSE         0x00000400
#define VERTEXSHADER_HASSPECULAR        0x00000800
#define VERTEXSHADER_HASBACKDIFFUSE     0x00001000
#define VERTEXSHADER_HASBACKSPECULAR    0x00002000

// VertexShaderSlot::SizeAndType of a slot no stream feeds: no elements, floats
#define SIZEANDTYPE_DISABLED            2

// Light::Flags
#define LIGHT_SET                       0x00000001
#define LIGHT_STATEBLOCK_ENABLED        0x00000004

// The driver's own bits in D3D__DirtyFlags, and what a new device has to send
#define D3DDIRTYFLAG_DIRECT_INPUT       0x40000000
#define D3DDIRTYFLAG_DIRECT_MODELVIEW   0x80000000
#define D3DDIRTYFLAG_REALLY_FILTHY      0x00007f7f

#define PUSHER_FENCE_COUNT              64

// What the null hardware reads and writes as its registers
extern DWORD g_NullHardwareGetPut[2];

namespace D3D {

class CDevice;

extern CDevice g_Device;
extern CDevice *g_pDevice;

// The handle of a vertex shader made from a declaration is its address with the low bit set; any other is an FVF.
inline BOOL IsVertexProgram(DWORD Handle)
{
    return Handle & D3DFVF_RESERVED0;
}
// What screen space is offset by, to put the hardware's pixel centers where Direct3D has them
const float KELVIN_BORDER = 0.53125f;

// The guard band, which D3DCAPS8 reports
const float KELVIN_CAPS_GUARD_BAND_BOTTOM = 1.0e8f;
const float KELVIN_CAPS_GUARD_BAND_RIGHT = 1.0e8f;
const float KELVIN_CAPS_GUARD_BAND_TOP = -1.0e8f;
const float KELVIN_CAPS_GUARD_BAND_LEFT = -1.0e8f;

// A fence as it stands in the push buffer. Its last two methods do nothing until BlockOnTime writes over them, to have
// the processor wait and interrupt.
struct FenceEncoding
{
    DWORD m_SemaphoreCommand;
    DWORD m_Time;
    union
    {
        struct
        {
            DWORD m_SetColorClearCommand1;
            DWORD m_SetColorClearArgument1;
            DWORD m_SetColorClearCommand2;
            DWORD m_SetColorClearArgument2;
        };
        struct
        {
            DWORD m_WaitForIdleCommand;
            DWORD m_WaitForIdleArgument;
            DWORD m_NoOperationCommand;
            DWORD m_FenceCommand;
        };
    };
};

// A point in the push buffer: the time its passing means, where it is encoded and what push buffers run before it
struct Fence
{
    DWORD Time;
    FenceEncoding *pEncoding;
    DWORD RunTotal;
};

struct Light
{
    D3DLIGHT8 Light8;
    DWORD Flags;
    D3DVECTOR Direction;
    float Falloff_L;
    float Falloff_M;
    float Falloff_N;
    float Scale;
    float W;
    Light *pNext;
};

// What SetStreamSource was given for a stream
struct Stream
{
    DWORD Stride;
    DWORD Offset;
    D3DVertexBuffer *pVertexBuffer;
};

struct PixelShader
{
    DWORD RefCount;
    DWORD D3DOwned;
    D3DPIXELSHADERDEF *pPSDef;
};

struct VertexShaderSlot
{
    DWORD StreamIndex;
    DWORD Offset;
    DWORD SizeAndType;
    BYTE Flags;
    BYTE Source;
};

struct VertexShader
{
    DWORD RefCount;
    DWORD Flags;
    DWORD ProgramSize;
    DWORD ProgramAndConstantsDwords;
    DWORD Dimensionality;
    VertexShaderSlot Slot[16];
    DWORD ProgramAndConstants[1];
};

// How the inline array paths copy one vertex attribute
struct InlineAttributeData
{
    DWORD UP_Count;
    DWORD UP_Delta;
};

class CDevice : public D3DDevice
{
public:
    XMETAL_PushBuffer m_Pusher;                         // +0x000
    DWORD m_StateFlags;
    DWORD m_TextureCubemapAndDimension[D3DTSS_MAXSTAGES];
    DWORD m_IndexBase;                                  // +0x01c
    DWORD m_CachedIndexBase;

    static DWORD m_PushBufferSize;
    static DWORD m_PushSegmentSize;

    PPUSH m_pPushBase;
    PPUSH m_pPushLimit;
    PPUSH m_pKickOff;
    DWORD m_CpuTime;                                    // +0x030
    volatile DWORD *m_pGpuTime;
    DWORD m_PusherLastSegment;
    DWORD m_PusherSegmentMask;
    DWORD m_PusherPutRunTotal;
    DWORD m_PusherLastSize;
    DWORD m_LastRunPushBufferTime;
    Fence *m_PusherSegment;
    Fence m_PusherFence[PUSHER_FENCE_COUNT];            // +0x050
    D3DPushBuffer *m_pPushBufferRecordResource;         // +0x350
    DWORD m_PushBufferRecordWrapSize;
    PPUSH m_pPushBufferRecordSavedThreshold;
    PPUSH m_pPushBufferRecordSavedPut;
    DWORD m_TextureControl0Enabled[D3DTSS_MAXSTAGES];
    PixelShader *m_pPixelShader;                        // +0x370
    DWORD m_ShaderUsesSpecFog;
    DWORD m_ShaderAdjustsTexMode;
    DWORD m_PSShaderStageProgram;
    VertexShader *m_pVertexShader;                      // +0x380
    DWORD m_VertexShaderHandle;
    DWORD m_VertexShaderStart;
    D3DIndexBuffer *m_pIndexBuffer;
    Light *m_pLights;                                   // +0x390
    DWORD m_LightCount;
    Light *m_pActiveLights;
    void *m_ReportAllocations[16];

    // The pixel shader debugger's
    DWORD m_dwOpcode;                                   // +0x3dc
    DWORD m_dwSnapshot;
    DWORD *m_pShaderCaptureBuffer;
    DWORD *m_pShaderCapturePtr;

    DWORD m_pPixelShaderConstants[16];                  // +0x3ec
    PixelShader m_UserPixelShader;                      // +0x42c
    BYTE *m_NvBase;                                     // +0x438
    DWORD m_cRefs;
    float m_WNear;                                      // +0x440
    float m_WFar;
    float m_InverseWFar;
    float m_ZScale;
    DWORD m_TexGenInverseNeeded;
    float m_SuperSampleScaleX;
    float m_SuperSampleScaleY;
    float m_SuperSampleScale;
    float m_SuperSampleLODBias;
    float m_AntiAliasScaleX;
    float m_AntiAliasScaleY;
    __declspec(align(16)) D3DMATRIX m_ProjectionViewportTransform;  // +0x470
    __declspec(align(16)) D3DMATRIX m_ModelViewTransform[4];
    __declspec(align(16)) D3DMATRIX m_ProjectionViewport;
    DWORD m_VertexShaderInputHandle;                    // +0x5f0
    DWORD m_VertexShaderInputCount;
    D3DSTREAM_INPUT m_VertexShaderInputStream[16];
    DWORD m_InlineVertexDwords;                         // +0x6b8
    DWORD m_InlineStartOffset;
    DWORD m_InlineDelta;
    InlineAttributeData m_InlineAttributeData[16];
    DWORD m_InlineAttributeCount;
    __declspec(align(16)) D3DMATRIX m_Transform[D3DTS_MAX];         // +0x750
    D3DVIEWPORT8 m_Viewport;                            // +0x9d0
    float m_ScreenSpaceOffsetX;
    float m_ScreenSpaceOffsetY;
    D3DMATERIAL8 m_Material;                            // +0x9f0
    D3DMATERIAL8 m_BackMaterial;
    D3DBaseTexture *m_Textures[D3DTSS_MAXSTAGES];       // +0xa78
    D3DPalette *m_Palettes[D3DTSS_MAXSTAGES];
    float m_PixelShaderConstants[16][4];                // +0xa98
    float m_VertexShaderConstants[D3DVS_CONSTREG_COUNT_XBOX][4];
    DWORD m_VertexShaderProgramSlots[136][4];  // +0x1798
    DWORD m_ConstantMode;                               // +0x2018
    D3DCOPYRECTSTATE m_CopyRectState;
    D3DCOPYRECTROPSTATE m_CopyRectRopState;
    DWORD m_MultiSampleType;                            // +0x205c
    DWORD m_SwapEffect;
    DWORD m_PresentationInterval;
    DWORD m_SwapTime[2];
    D3DSurface *m_pRenderTarget;                        // +0x2070
    D3DSurface *m_pZBuffer;
    DWORD m_FrameBufferCount;
    D3DSurface *m_pFrameBuffer[3];
    D3DSurface *m_pAutoDepthBuffer;
    D3DSurface m_BufferSurfaces[3];                     // +0x208c
    D3DSurface m_DepthStencilSurface;
    void *m_pFrameBufferBase;                           // +0x20ec
    void *m_pAntiAliasBufferBase;
    void *m_pAutoDepthBufferBase;
    D3DSurface *m_pSaveRenderTarget;
    D3DSurface *m_pSaveZBuffer;
    D3DBaseTexture *m_pSaveTexture;                     // +0x2100
    D3DVIEWPORT8 m_SaveViewport;
    D3DTILE m_Tile[D3DTILE_MAXTILES];                        // +0x211c
    D3DRECT m_ScissorsRects[D3DSCISSORS_MAX];
    DWORD m_ScissorsCount;                              // +0x225c
    BOOL m_ScissorsExclusive;
    volatile Nv206eControl *m_pControlDma;
    CMiniport m_Miniport;                               // +0x2268
    ULONG m_SwapCount;                                  // +0x2abc
    DWORD m_ColorContextDmaInstance;
    DWORD m_ZetaContextDmaInstance;
    DWORD m_CopyContextDmaInstance;
    BYTE *m_pCachedContiguousMemoryBase;
    volatile NvNotification *m_pMemCopyNotifiers;       // +0x2ad0
    volatile NvNotification *m_pKelvinNotifiers;

    HRESULT Init(D3DPRESENT_PARAMETERS *pPresentationParameters);
    void UnInit();
    HRESULT InitializeFrameBuffers(D3DPRESENT_PARAMETERS *pPresentationParameters);
    void FreeFrameBuffers();
    void SetStateUP();
    void SetStateVB(DWORD BaseVertex);
    void KickOff();
    void InitializePushBuffer();
    void UninitializePushBuffer();

    // Where the processor has told the chip the push buffer ends, and where the chip reads.
    void HwPut(PPUSH pPush)
    {
        m_pControlDma->Put = GetGPUAddress((void *)pPush);
    }

    PPUSH HwGet()
    {
        return (PPUSH)GetWriteCombinedAddress(m_pControlDma->Get);
    }

    // Where the chip is in the main push buffer: while it runs another, the address it returns to
    PPUSH GpuGet()
    {
        PPUSH pGet = HwGet();

        if ((pGet < m_pPushBase) || (pGet >= m_pPushLimit))
        {
            pGet = (PPUSH)GetWriteCombinedAddress(
                REG_RD32(m_NvBase, NV_PFIFO_CACHE1_DMA_SUBROUTINE) & ~1);
        }

        return pGet;
    }

    // The time of the last fence the chip has passed
    DWORD GpuTime()
    {
        return *m_pGpuTime;
    }

    DWORD Age(DWORD Time)
    {
        return m_CpuTime - Time;
    }

    BOOL IsTimePending(DWORD Time)
    {
        return Age(Time) < Age(GpuTime());
    }

    __forceinline PPUSH StartPush();

    __forceinline void EndPush(PPUSH pPush)
    {
        m_Pusher.m_pPut = pPush;
    }

    // Records when the processor was last told to read a resource, so a lock knows what to wait for.
    __forceinline void RecordResourceReadPush(D3DResource *pResource)
    {
        pResource->Lock = m_CpuTime;
    }

    // The same for a surface about to be written; a texture's level counts for the texture.
    __forceinline void RecordSurfaceWritePush(D3DResource *pResource)
    {
        D3DResource *pParent = ((D3DSurface *)pResource)->Parent;
        if (pParent)
            pResource = pParent;
        pResource->Lock = m_CpuTime;
    }
};

extern Stream g_Stream[16];
extern VertexShader g_FvfVertexShader;
extern BYTE g_SlotMapping[];

extern BOOL g_FlickerFilterSet;
extern BOOL g_SoftDisplayFilterSet;
extern DWORD g_FlickerFilterValue;
extern BOOL g_SoftDisplayFilterValue;

// The sizes of the vertex attributes' types, by the type's code
D3DCONST BYTE g_UnitsOfElement[] = { 0, 1, 2, 3, 4, 0, 0, 3 };
D3DCONST BYTE g_BytesPerUnit[] = { 1, 2, 4, 0, 1, 2, 4 };

// The hardware's minification filter, by D3DTSS_MINFILTER - 1 and D3DTSS_MIPFILTER
D3DCONST DWORD g_MinFilter[2][3] =
{
    0x00010000, 0x00030000, 0x00050000,
    0x00020000, 0x00040000, 0x00060000,
};

PPUSH WINAPI MakeSpace();
extern "C" PPUSH WINAPI XMETAL_StartPushCount(CDevice *pDevice, DWORD Count);

void WINAPI InitializeD3dState();
void WINAPI InitializeHardware();
void WINAPI UpdateProjectionViewportTransform();
void WINAPI RestoreVertexShaders(CONST DWORD *pProgram, DWORD Dwords);

void WINAPI SetState();
void WINAPI LazySetCombiners(CDevice *pDevice);
void WINAPI LazySetLights(CDevice *pDevice);
void WINAPI LazySetTextureTransform(CDevice *pDevice);
void WINAPI LazySetTransform(CDevice *pDevice);

PPUSH D3DFASTCALL CommonSetControl0(CDevice *pDevice, PPUSH pPush);
void D3DFASTCALL CommonSetDebugRegisters();
void D3DFASTCALL CommonSetPassthroughProgram(CDevice *pDevice);
PPUSH D3DFASTCALL CommonSetTextureBumpEnv(CDevice *pDevice, PPUSH pPush);
PPUSH D3DFASTCALL CommonSetViewport(CDevice *pDevice, PPUSH pPush);

__forceinline PPUSH CDevice::StartPush()
{
    PPUSH pPush = m_Pusher.m_pPut;
    if (pPush >= m_Pusher.m_pThreshold)
        pPush = MakeSpace();
    return pPush;
}

__forceinline DWORD MinFilter(DWORD MinFilter, DWORD MipFilter)
{
    return g_MinFilter[MinFilter - 1][MipFilter];
}

}

// What the library keeps in global names beside d3d8.h's
extern "C" {

extern XMETAL_PushBuffer *g_pPushBuffer;
extern DWORD D3D__GpuReg;
extern DWORD D3D__AvInfo;

}

#endif
