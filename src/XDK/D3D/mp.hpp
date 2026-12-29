/* The miniport: the part of the driver that owns the graphics processor's registers. */
#ifndef D3D_MP_HPP
#define D3D_MP_HPP

// The instance memory the miniport claims from the kernel, for the hash table, the contexts and the DMA objects
#define INSTANCE_MEM_MAXSIZE    0x5000

// A register or a word of instance memory; instance addresses count 16 bytes.
#define INST_RD32(Base, Inst, Offset)           REG_RD32(Base, (((Inst) + (NV_PRAMIN >> 4)) << 4) + (Offset))
#define INST_WR32(Base, Inst, Offset, Value)    REG_WR32(Base, (((Inst) + (NV_PRAMIN >> 4)) << 4) + (Offset), Value)

// Writes state behind the RDI index and data registers.
#define RDI_REG_WR32(Base, Select, Address, Value) \
    { REG_WR32(Base, Select, Address); REG_WR32(Base, NV_IGRAPH_TC_MINTFCDEBUG_DATA, Value); }

// The NV20's FIFO channels, and the bytes one takes in instance memory
#define NUM_FIFOS_NV20          2
#define FC1_SIZE_NV20           0x40

// The bytes a graphics context takes in instance memory
#define NV20_GR_CONTEXT_SIZE    0x37f0

// The driver's own methods: what a NV097_NO_OPERATION with a data word asks of the interrupt handler
#define NVX_FLIP_IMMEDIATE          1
#define NVX_FLIP_SYNCHRONIZED       2
#define NVX_PUSH_BUFFER_RUN         3
#define NVX_PUSH_BUFFER_FIXUP       4
#define NVX_FENCE                   5
#define NVX_WRITE_CALLBACK          6
#define NVX_READ_CALLBACK           7
#define NVX_DXT1_NOISE_ENABLE       8
#define NVX_WRITE_REGISTER_VALUE    9

namespace D3D {

inline ULONG REG_RD32(void *Ptr, ULONG Addr)
{
    return *((volatile DWORD *)((BYTE *)(Ptr) + (Addr)));
}

inline void REG_WR32(void *Ptr, ULONG Addr, ULONG Val)
{
    *((volatile DWORD *)((BYTE *)(Ptr) + (Addr))) = Val;
}

inline BYTE REG_RD08(void *Ptr, ULONG Addr)
{
    return *((volatile BYTE *)((BYTE *)(Ptr) + (Addr)));
}

inline void REG_WR08(void *Ptr, ULONG Addr, BYTE Val)
{
    *((volatile BYTE *)((BYTE *)(Ptr) + (Addr))) = Val;
}

struct DISPLAYMODE
{
    DWORD AvInfo;
    WORD Width;
    WORD Height;
    DWORD DisplayMode;
};

extern const DISPLAYMODE g_DisplayModes[193];
const DISPLAYMODE * WINAPI GetTableForCurrentAvInfo();

// The control area of a DMA channel
struct Nv206eControl
{
    DWORD Ignored00[0x10];
    DWORD Put;
    DWORD Get;
    DWORD Reference;
    DWORD Ignored01[0x7ed];
};

// What the processor writes when a notifier fires
struct NvNotification
{
    struct
    {
        DWORD nanoseconds[2];
    } timeStamp;
    DWORD info32;
    WORD info16;
    WORD status;
};

class CMiniport
{
public:
    struct GENERALINFO
    {
        ULONG ChipId;
        ULONG VideoRamSize;
        ULONG VideoRamType;
        ULONG ChipIntrEn0;
        ULONG MpVIPSlavePresent;
        ULONG CrystalFreq;
        ULONG MaskRevision;
    };

    struct DACINFO
    {
        ULONG MClk;
        ULONG VClk;
        ULONG NVClk;
        ULONG MPllM;
        ULONG MPllN;
        ULONG MPllO;
        ULONG MPllP;
        ULONG VPllM;
        ULONG VPllN;
        ULONG VPllO;
        ULONG VPllP;
        ULONG NVPllM;
        ULONG NVPllN;
        ULONG NVPllO;
        ULONG NVPllP;
    };

    struct HALINFO
    {
        LONG FifoChID;
        ULONG FifoMode;
        BOOL FifoInUse;
        ULONG FifoInstance;
        ULONG FifoAllocCount;
        LONG FifoCacheDepth;
        ULONG FifoObjectCount;
        ULONG FifoIntrEn0;
        ULONG FifoRetryCount;
        ULONG FifoUserBase;
        ULONG FifoContextAddr1;
        ULONG FifoContextAddr2;
        ULONG HashTableAddr;
        ULONG GrChID;
        ULONG GrCtxTable[NUM_FIFOS_NV20];
        ULONG GrCtxTableBase;
        ULONG GrCurrentObjects3d[2];
        ULONG FbSave0;
        ULONG FbSave1;
        ULONG McSave;
        ULONG McSaveIntrEn0;
    };

    struct VIDEOMODETIMING
    {
        ULONG HorizontalVisible;
        ULONG VerticalVisible;
        ULONG Refresh;
        ULONG HorizontalTotal;
        ULONG HorizontalBlankStart;
        ULONG HorizontalRetraceStart;
        ULONG HorizontalRetraceEnd;
        ULONG HorizontalBlankEnd;
        ULONG VerticalTotal;
        ULONG VerticalBlankStart;
        ULONG VerticalRetraceStart;
        ULONG VerticalRetraceEnd;
        ULONG VerticalBlankEnd;
        ULONG PixelClock;
        ULONG HorizontalSyncPolarity;
        ULONG VerticalSyncPolarity;
    };

    // A hardware object: a DMA context or a graphics object
    struct OBJECTINFO
    {
        ULONG Handle;
        USHORT SubChannel;
        USHORT Engine;
        ULONG ClassNum;
        ULONG Instance;

        void Init()
        {
            memset(this, 0, sizeof(*this));
        }
    };

    struct VBLANKFLIPS
    {
        BOOL Pending;
        ULONG Offset;
    };

    // What the interrupt handler needs to fix up a push buffer in write-combined memory as it runs
    struct PUSHBUFFERFIXUPINFO
    {
        DWORD *pFixupData;
        BYTE *pStart;
        DWORD ReturnOffset;
        DWORD *ReturnAddress;
    };

    void *m_RegisterBase;                               // +0x000
    ULONG m_SurfacePitch;
    ULONG m_DisplayMode;
    ULONG m_Format;
    void *m_InstMem;
    KINTERRUPT m_InterruptObject;                       // +0x014
    KDPC m_Dpc;
    BOOL m_InterruptsEnabled;
    GENERALINFO m_GenInfo;                              // +0x0a4
    DACINFO m_DacInfo;                                  // +0x0c0
    HALINFO m_HalInfo;                                  // +0x0fc
    VIDEOMODETIMING m_VideoModeTiming;                  // +0x158
    ULONG m_VideoModeDepth;
    ULONG m_FreeInstAddr;
    HAL_SHUTDOWN_REGISTRATION m_ShutdownRegistration;   // +0x1a0
    VBLANKFLIPS m_VBlankFlips[2];
    D3DSWAPCALLBACK m_pSwapCallback;                    // +0x1c0
    D3DVBLANKCALLBACK m_pVerticalBlankCallback;
    KEVENT m_VerticalBlankEvent;
    KEVENT m_BusyBlockEvent;
    ULONG m_CurrentAvInfo;                              // +0x1e8
    BOOL m_FirstFlip;
    ULONG m_VBlankFlipCount;
    ULONG m_VBlankCount;
    ULONG m_VBlankCountAtLastFlip;
    ULONG m_VBlanksBetweenFlips;
    ULONG m_FlipCount;                                  // +0x200
    BOOL m_OrImmediate;
    ULONG m_TimeBetweenVBlanks;
    ULONG m_TimeOfLastVBlank;
    ULONG m_TimeOfLastFlip;
    D3DGAMMARAMP m_GammaRamp[2];                        // +0x214
    BOOL m_GammaUpdated[2];
    ULONG m_GammaCurrentIndex;
    ULONG m_OverlayVBlank;
    ULONG m_DebugRegister[11];                          // +0x824
    ULONG m_PusherGetRunTotal;

    BOOL InitHardware();
    static DWORD WINAPI GetPresentFlagsFromAvInfo(DWORD AvInfo);
    static DWORD WINAPI GetDisplayCapabilities();
    void SetVideoMode(DWORD Width, DWORD Height, DWORD RefreshRate, DWORD Flags, D3DFORMAT Format,
                      DWORD PresentationInterval, DWORD Pitch);
    BOOL InitDMAChannel(ULONG Class, OBJECTINFO *ErrorContext, OBJECTINFO *DataContext, ULONG Offset,
                        void **ppChannel);
    BOOL BindToChannel(OBJECTINFO *Object);
    BOOL CreateGrObject(ULONG Handle, ULONG ClassNum, OBJECTINFO *Object);
    BOOL CreateCtxDmaObject(ULONG Dma, ULONG ClassNum, PVOID Base, ULONG Limit, OBJECTINFO *Object);
    BOOL CreateTile(ULONG TileRegion, ULONG Offset, ULONG Size, ULONG Pitch, ULONG MemType, ULONG ZTag,
                    ULONG ZOffset);
    BOOL DestroyTile(ULONG TileRegion, ULONG ZOffset);
    void ShutdownEngines();
    void DacProgramGammaRamp(D3DGAMMARAMP *pRamp);
    BOOL IsFlipPending();
    void DacProgramVideoStart(ULONG Start);
    ULONG GetTime();
    static BOOLEAN WINAPI Isr(PKINTERRUPT Interrupt, void *ServiceContext);
    static void WINAPI Dpc(PKDPC Dpc, void *DpcContext, void *Arg1, void *Arg2);
    static void WINAPI ShutdownNotification(HAL_SHUTDOWN_REGISTRATION *Registration);
    void TilingUpdateIdle(ULONG *pPush);
    void FixupPushBuffer(PUSHBUFFERFIXUPINFO *pPushBufferFixupInfo, ULONG Method);

private:
    BOOL InitEngines();
    BOOL LoadEngines();
    BOOL MapRegisters();
    BOOL GetGeneralInfo();
    void InitGammaRamp(ULONG RampNo);
    void SoftwareMethod(ULONG Method, ULONG Data);
    ULONG ReserveInstMem(ULONG Blocks);
    void GetAddressInfo(PVOID pLinearAddress, PVOID *ppAddress, ULONG *pAddressSpace, BOOL IsAlias);
    ULONG ServiceGrInterrupt();
    ULONG VBlank();
    void VBlankFlip(ULONG Offset, ULONG FlipTime);
    ULONG ServiceFifoInterrupt();

    void HalMcControlInit();
    void HalFbControlInit();
    void HalVideoControlInit();
    void HalGrControlInit();
    void HalGrControlLoad();
    void HalGrIdle();
    void HalGrLoadChannelContext(ULONG ChID);
    void HalGrUnloadChannelContext(ULONG ChID);
    void HalGrInitObjectContext(ULONG Instance, ULONG ClassNum);
    void HalGrInit3d();
    void HalFifoControlInit();
    void HalFifoControlLoad();
    void HalFifoContextSwitch(ULONG ChID);
    void HalFifoAllocDMA(ULONG FetchTrigger, ULONG FetchSize, ULONG FetchRequests, OBJECTINFO *DataContext);
    void HalFifoHashAdd(ULONG Entry, ULONG Handle, ULONG ChID, ULONG Instance, ULONG Engine);
    void HalDacControlInit();
    void HalDacLoad();
};

}

#endif
