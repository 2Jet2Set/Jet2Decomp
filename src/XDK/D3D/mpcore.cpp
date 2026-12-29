// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The miniport core. */
#include "precomp.hpp"

#define CRYSTAL_166     16666666

// GetAddressInfo: where an address lies
#define ADDR_SYSMEM     1
#define ADDR_FBMEM      2
#define ADDR_AGPMEM     3

#pragma optimize("s", on)

namespace D3D {

// Address: 0x00194520
// Status: matching
// mphal.cpp calls it out of line.
inline ULONG
CMiniport::ReserveInstMem(ULONG blocks)
{
    ULONG instance = m_FreeInstAddr;
    m_FreeInstAddr += blocks;
    return instance;
}

// Address: 0x00194533
// Status: matching
void
CMiniport::InitGammaRamp(ULONG RampNo)
{
    D3DGAMMARAMP *GammaRamp = &(m_GammaRamp[RampNo]);

    for (DWORD i = 0; i < 256; i++)
    {
        GammaRamp->red[i] = (BYTE)i;
        GammaRamp->green[i] = (BYTE)i;
        GammaRamp->blue[i] = (BYTE)i;
    }
}

// Address: 0x00194573
// Status: matching
BOOL
CMiniport::InitDMAChannel(
    ULONG Class,
    OBJECTINFO *ErrorContext,
    OBJECTINFO *DataContext,
    ULONG Offset,
    PVOID *ppChannel
    )
{
    ULONG FetchTrigger = 128;
    ULONG FetchSize = 128;
    ULONG FetchRequests = 8;
    m_HalInfo.FifoChID = 0;
    m_HalInfo.FifoMode = 0;
    m_HalInfo.FifoAllocCount = 0;
    m_HalInfo.FifoObjectCount = 0;
    m_HalInfo.FifoInstance = ReserveInstMem(NV20_GR_CONTEXT_SIZE >> 4);

    HalFifoAllocDMA(FetchTrigger, FetchSize, FetchRequests, DataContext);

    *ppChannel = (VOID *)((ULONG)m_RegisterBase + ((m_HalInfo.FifoChID + 0x80) << 16));

    return TRUE;
}

// Address: 0x001945D6
// Status: matching
BOOL
CMiniport::BindToChannel(
    OBJECTINFO *Object
    )
{
    ULONG Entry;
    ULONG Hash;
    ULONG Handle = Object->Handle;

    Hash = ((Handle >> 11) ^ Handle);
    Hash = ((Hash >> 11) ^ Handle) & 0x7ff;

    Entry = Hash;

    HalFifoHashAdd(Entry, Object->Handle, m_HalInfo.FifoChID, Object->Instance,
                   Object->Engine);

    return TRUE;
}

// Address: 0x0019460A
// Status: matching
BOOL
CMiniport::MapRegisters()
{
    BYTE *RegisterBase;
    ULONG CurrentValue;

    // Map GPU register space.

    m_RegisterBase = (PVOID)XPCICFG_GPU_MEMORY_REGISTER_BASE_0;
    RegisterBase = (BYTE *)XPCICFG_GPU_MEMORY_REGISTER_BASE_0;

    // Enable bus mastering using the CONFIG_PCI_NV1 register.

    CurrentValue = REG_RD32(RegisterBase, NV_PBUS_PCI_NV_1);
    CurrentValue |= (1 << 2);
    REG_WR32(RegisterBase, NV_PBUS_PCI_NV_1, CurrentValue);

    // Disable the VBLANK and TIMER interrupts on startup.

    REG_WR32(RegisterBase, NV_PCRTC_INTR_EN_0, 0x00000000);

    REG_WR32(RegisterBase, NV_PTIMER_INTR_EN_0, 0x00000000);

    return TRUE;
}

// Address: 0x00194635
// Status: matching
BOOL
CMiniport::GetGeneralInfo()
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    // Chip ID: bits 16-31 of PCI_NV_0, revision ignored.
    m_GenInfo.ChipId = REG_RD32(RegisterBase, NV_PBUS_PCI_NV_0);
    m_GenInfo.ChipId >>= 16;
    m_GenInfo.ChipId &= 0xfffc;

    m_GenInfo.MaskRevision = REG_RD32(RegisterBase, NV_PBUS_PCI_NV_2) & 0xff;

    m_GenInfo.VideoRamSize = REG_RD32(RegisterBase, NV_PFB_CSTATUS);

    m_GenInfo.CrystalFreq = CRYSTAL_166;

    return TRUE;
}

// Address: 0x00194676
// Status: matching
BOOL
CMiniport::InitEngines()
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    // Disable ROM.
    REG_WR32(RegisterBase, NV_PBUS_PCI_NV_12, 0);

    // Max out the chip's PCI latency timer.
    REG_WR32(RegisterBase, NV_PBUS_PCI_NV_3, NV_PBUS_PCI_NV_3_LATENCY_TIMER_248);

    HalMcControlInit();

    m_GenInfo.ChipIntrEn0 = NV_PMC_INTR_EN_0_INTA_HARDWARE;

    // Numerator and denominator of the timer from the NVCLK.
    INT num = m_DacInfo.NVClk;
    INT den = 31250000;
    while ((num % 2 == 0) && (den % 2 == 0))
    {
        num /= 2;
        den /= 2;
    }
    while ((num % 5 == 0) && (den % 5 == 0))
    {
        num /= 5;
        den /= 5;
    }
    while ((num > 2 * NV_PTIMER_NUMERATOR_MASK) || (den > 2 * NV_PTIMER_DENOMINATOR_MASK))
    {
        num /= 2;
        den /= 2;
    }
    num = (num + 1) / 2;
    den = (den + 1) / 2;

    REG_WR32(RegisterBase, NV_PTIMER_NUMERATOR, num);
    REG_WR32(RegisterBase, NV_PTIMER_DENOMINATOR, den);
    REG_WR32(RegisterBase, NV_PTIMER_ALARM_0, 0xFFFFFFFF);

    HalFbControlInit();

    HalDacControlInit();

    // Initialize the first gamma ramp to identity.
    InitGammaRamp(0);

    HalVideoControlInit();

    m_HalInfo.GrChID = NUM_FIFOS_NV20;
    HalGrControlInit();

    HalFifoControlInit();

    return TRUE;
}

// Address: 0x00194780
// Status: matching
BOOL
CMiniport::LoadEngines()
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    // Enable all devices and interrupts.  The AGP command register is
    // toggled around the (here omitted) instance memory read.
    volatile ULONG *pAgpCommand = (volatile ULONG *)(RegisterBase + NV_PBUS_PCI_NV_19);
    ULONG data = *pAgpCommand;
    *pAgpCommand = data & ~NV_PBUS_PCI_NV_19_AGP_COMMAND_MASK;
    *pAgpCommand = data;

    REG_WR32(RegisterBase, NV_PMC_ENABLE, 0xFFFFFFFF);
    REG_WR32(RegisterBase, NV_PMC_INTR_EN_0, m_GenInfo.ChipIntrEn0);

    HalDacLoad();

    LARGE_INTEGER SysTime;
    TIME_FIELDS TimeField;
    ULONG days;
    ULONG sec5;

    static const BYTE tmrMonthDays[12] =
    {
        31, 28, 31, 30,
        31, 30, 31, 31,
        30, 31, 30, 31
    };

    // Time in the format the timer expects (4.295 second increments since 1970).
    KeQuerySystemTime(&SysTime);
    RtlTimeToTimeFields(&SysTime, &TimeField);

    if (TimeField.Year > 1990)
        TimeField.Year -= 1990;
    days = TimeField.Year * 365 + (TimeField.Year + 1) / 4;

    if (!((TimeField.Year + 2) & 3) && (TimeField.Month > 2))
        days++;
    while (--TimeField.Month)
        days += tmrMonthDays[TimeField.Month];
    days += TimeField.Day;

    sec5 = days * 20117 + TimeField.Hour * 838 + (TimeField.Minute * 257698 + TimeField.Second * 4295) / 1000;

    // 4.295 second increments between 1970 and 1990.
    sec5 += 146951526;

    REG_WR32(RegisterBase, NV_PTIMER_TIME_0, 0);
    REG_WR32(RegisterBase, NV_PTIMER_TIME_1, sec5);

    // Disable data from the FIFO.
    REG_WR32(RegisterBase, NV_PGRAPH_FIFO, 0x0);

    HalGrControlLoad();

    REG_WR32(RegisterBase, NV_PGRAPH_INTR, 0xFFFFFFFF);
    REG_WR32(RegisterBase, NV_PGRAPH_INTR_EN, 0xFFFFFFFF);

    HalFifoControlLoad();

    REG_WR32(RegisterBase, NV_PFIFO_INTR_0, 0xFFFFFFFF);
    REG_WR32(RegisterBase, NV_PFIFO_INTR_EN_0, m_HalInfo.FifoIntrEn0);

    return TRUE;
}

// Address: 0x001948B9
// Status: matching
void
CMiniport::GetAddressInfo(
    PVOID pLinearAddress,
    PVOID *ppAddress,
    ULONG *pAddressSpace,
    BOOL IsAlias
    )
{
    if (IsAlias)
    {
        // Alias memory is treated as AGP memory for the GPU.
        *ppAddress = (VOID *)(GetPhysicalOffset(pLinearAddress) | 0x40000000);
        *pAddressSpace = ADDR_AGPMEM;
    }
    else if (((ULONG)pLinearAddress & 0xf0000000) != 0x80000000)
    {
        // 0-64 MB range is treated as video memory.
        *ppAddress = pLinearAddress;
        *pAddressSpace = ADDR_FBMEM;
    }
    else
    {
        // Contiguous system memory.
        *ppAddress = (PVOID)GetGPUAddress(pLinearAddress);
        *pAddressSpace = ADDR_SYSMEM;
    }
}

// Address: 0x00194913
// Status: matching
BOOL
CMiniport::CreateCtxDmaObject(
    ULONG Dma,
    ULONG ClassNum,
    PVOID Base,
    ULONG Limit,
    OBJECTINFO *Object
    )
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    ULONG RegValue = 0;
    PVOID Address = NULL;
    ULONG AddressSpace = 0;
    ULONG PteInfo;
    ULONG PteAdjust;

    GetAddressInfo(Base, &Address, &AddressSpace, FALSE);

    PteInfo = (ULONG)(Address) | 3;

    // VidMem or Agp take 1 instance memory unit (16 bytes).
    ULONG Instance = ReserveInstMem(1);

    switch (ClassNum)
    {
        case NV01_CONTEXT_DMA_FROM_MEMORY:
            RegValue |= 2;
            break;

        case NV01_CONTEXT_DMA_TO_MEMORY:
            RegValue |= 3;
            break;

        case NV01_CONTEXT_DMA_IN_MEMORY:
            RegValue |= 0x3d;
            break;

        default:
            __assume(0);
    }

    PteAdjust = (ULONG)((ULONG)Address & 0x0FFF);

    RegValue |= PteAdjust << 20;

    RegValue |= NV_DMA_PAGE_ENTRY_LINEAR;
    RegValue |= NV_DMA_PAGE_TABLE_PRESENT;

    if (AddressSpace == ADDR_FBMEM)
    {
        RegValue |= NV_DMA_TARGET_NODE_NVM;
    }
    else if (AddressSpace == ADDR_AGPMEM)
    {
        RegValue |= NV_DMA_TARGET_NODE_AGP;
    }
    else if (AddressSpace == ADDR_SYSMEM)
    {
        RegValue |= NV_DMA_TARGET_NODE_PCI;
    }

    // The host's semaphore context dma check only accepts COHERENCY_CACHED.
    INST_WR32(RegisterBase, Instance, 8, PteInfo);
    INST_WR32(RegisterBase, Instance, 12, PteInfo);

    RegValue |= NV_DMA_FLAGS_MAPPING_COHERENCY_CACHED;

    INST_WR32(RegisterBase, Instance, 0, RegValue);
    INST_WR32(RegisterBase, Instance, 4, Limit);

    Object->Init();
    Object->Handle = Dma;
    Object->ClassNum = ClassNum;
    Object->Instance = Instance;
    Object->Engine = 0;

    return TRUE;
}

// Address: 0x001949E2
// Status: matching
// Reserves instance memory for a graphics object, initializes its context and
// binds it to the channel. The case list includes NV15_IMAGE_BLIT (0x9f):
// without it the decision tree differs.
BOOL
CMiniport::CreateGrObject(
    ULONG Handle,
    ULONG ClassNum,
    OBJECTINFO *Object
    )
{
    ULONG InstSize;
    ULONG Instance;
    BOOL Is3D = FALSE;

    // Almost all graphics objects except kelvin take 16 bytes of instance
    // memory.
    switch (ClassNum)
    {
        case NV20_KELVIN_PRIMITIVE:
            InstSize = 0x33 * 16;
            Is3D = TRUE;
            break;

        case NV04_CONTEXT_PATTERN:
        case NV04_CONTEXT_COLOR_KEY:
        case NV03_CONTEXT_ROP:
        case NV01_CONTEXT_BETA:
        case NV04_CONTEXT_BETA:
        case NV01_CONTEXT_CLIP_RECTANGLE:
        case NV10_CONTEXT_SURFACES_2D:
        case NV15_IMAGE_BLIT:
        case NV03_MEMORY_TO_MEMORY_FORMAT:
        case NV01_NULL:
            InstSize = 1 * 16;
            break;

        default:
            __assume(0);
    }

    Instance = ReserveInstMem(InstSize >> 4);

    if (Is3D)
    {
        m_HalInfo.GrCurrentObjects3d[m_HalInfo.FifoChID] = Instance;

        HalGrInit3d();
    }

    HalGrInitObjectContext(Instance, ClassNum);

    Object->Init();
    Object->Handle = Handle;
    Object->ClassNum = ClassNum;
    Object->Instance = Instance;
    Object->Engine = NV_RAMHT_ENGINE_GRAPHICS;

    BindToChannel(Object);

    return TRUE;
}

// Address: 0x00194A72
// Status: matching
// Waits for the FIFO, the graphics engine and the pusher to drain, then
// disables the pusher and returns its previous state in *dmapush.
void
CMiniport::TilingUpdateIdle(
    ULONG *dmapush
    )
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    while (!(REG_RD32(RegisterBase, NV_PFIFO_CACHE1_STATUS) & NV_PFIFO_CACHE1_STATUS_LOW_MARK_EMPTY)
           || !(REG_RD32(RegisterBase, NV_PFIFO_RUNOUT_STATUS) & NV_PFIFO_RUNOUT_STATUS_LOW_MARK_EMPTY)
           || (REG_RD32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH) & NV_PFIFO_CACHE1_DMA_PUSH_STATE_BUSY))
    {
        ServiceFifoInterrupt();

        if (REG_RD32(RegisterBase, NV_PGRAPH_INTR))
            ServiceGrInterrupt();

        if (REG_RD32(RegisterBase, NV_PMC_INTR_0) & NV_PMC_INTR_0_PCRTC_PENDING)
            VBlank();
    }

    // Disable the dma pusher and wait until it is idle.
    *dmapush = REG_RD32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH, 0);

    while (REG_RD32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH) & NV_PFIFO_CACHE1_DMA_PUSH_STATE_BUSY)
        ;
}

// Address: 0x00194ADD
// Status: matching
BOOL
CMiniport::InitHardware()
{
    ULONG InterruptVector;
    KIRQL InterruptIrql;
    ULONG AGPCmd;

    KeInitializeDpc(&m_Dpc, CMiniport::Dpc, this);
    KeInitializeEvent(&m_BusyBlockEvent, NotificationEvent, TRUE);
    KeInitializeEvent(&m_VerticalBlankEvent, NotificationEvent, TRUE);

    if (!MapRegisters())
        return FALSE;

    if (!GetGeneralInfo())
        return FALSE;

    InterruptVector = HalGetInterruptVector(XPCICFG_GPU_IRQ, &InterruptIrql);

    KeInitializeInterrupt(&m_InterruptObject, CMiniport::Isr, this,
                          InterruptVector, InterruptIrql, LevelSensitive, TRUE);

    if (!KeConnectInterrupt(&m_InterruptObject))
        return FALSE;

    // Shut the hardware down when the system shuts down.
    m_ShutdownRegistration.NotificationRoutine = CMiniport::ShutdownNotification;
    m_ShutdownRegistration.Priority = 0;

    HalRegisterShutdownNotification(&m_ShutdownRegistration, TRUE);

    if (!InitEngines())
        return FALSE;

    for (DWORD Ramp = 0; Ramp < 2; Ramp++)
    {
        D3DGAMMARAMP *GammaRamp = &(m_GammaRamp[Ramp]);

        for (DWORD i = 0; i < 256; i++)
        {
            GammaRamp->red[i] = (BYTE)i;
            GammaRamp->green[i] = (BYTE)i;
            GammaRamp->blue[i] = (BYTE)i;
        }
    }

    // Set up the field GPIO pin.
    _outp(XPCICFG_LPCBRIDGE_IO_REGISTER_BASE_0 + 0xC0, 0x01);

    // Raise the AGP read request queue depth the kernel left at a low value.
    HalReadWritePCISpace(1, 0, 0x4C, &AGPCmd, sizeof(AGPCmd), FALSE);

    AGPCmd |= 0x1F000000;

    HalReadWritePCISpace(1, 0, 0x4C, &AGPCmd, sizeof(AGPCmd), TRUE);

    m_InterruptsEnabled = TRUE;

    if (!LoadEngines())
        return FALSE;

    return TRUE;
}

// Address: 0x00194C3F
// Status: matching
// Programs a tile region in PFB and PGRAPH (and the Z compression registers)
// until both read back the same. The tile value is written out in each arm of
// the depth-buffer test as; VC7 merges the arms.
BOOL
CMiniport::CreateTile(
    ULONG TileRegion,
    ULONG Offset,
    ULONG Size,
    ULONG Pitch,
    ULONG MemType,
    ULONG ZTag,
    ULONG ZOffset
    )
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;
    ULONG dmapush;

    // Idle graphics: PFB and PGRAPH tile registers must be written together.
    TilingUpdateIdle(&dmapush);

    // Only the upper bits of PFB_TLIMIT can be compared after a readback.
    do
    {
        HalGrIdle();

        REG_WR32(RegisterBase, NV_PFB_TLIMIT(TileRegion), Offset + Size - 1);
        REG_WR32(RegisterBase, NV_PFB_TSIZE(TileRegion), Pitch);
        REG_WR32(RegisterBase, NV_PGRAPH_TLIMIT(TileRegion), Offset + Size - 1);
        REG_WR32(RegisterBase, NV_PGRAPH_TSIZE(TileRegion), Pitch);

        // BANK0_SENSE is set for depth buffers only.
        if (MemType & D3DTILE_FLAGS_ZBUFFER)
        {
            REG_WR32(RegisterBase, NV_PGRAPH_TILE(TileRegion),
                     Offset | NV_PFB_TILE_REGION_VALID | NV_PFB_TILE_BANK0_SENSE_1);
            REG_WR32(RegisterBase, NV_PFB_TILE(TileRegion),
                     Offset | NV_PFB_TILE_REGION_VALID | NV_PFB_TILE_BANK0_SENSE_1);
            RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                         NV_IGRAPH_TC_MINTFCDEBUG_TILE_ADDRESS(TileRegion),
                         Offset | NV_PFB_TILE_REGION_VALID | NV_PFB_TILE_BANK0_SENSE_1);
        }
        else
        {
            REG_WR32(RegisterBase, NV_PGRAPH_TILE(TileRegion), Offset | NV_PFB_TILE_REGION_VALID);
            REG_WR32(RegisterBase, NV_PFB_TILE(TileRegion), Offset | NV_PFB_TILE_REGION_VALID);
            RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                         NV_IGRAPH_TC_MINTFCDEBUG_TILE_ADDRESS(TileRegion), Offset | NV_PFB_TILE_REGION_VALID);
        }
        RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                     NV_IGRAPH_TC_MINTFCDEBUG_TLIMIT_ADDRESS(TileRegion),
                     Offset + Size - 1);
        RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                     NV_IGRAPH_TC_MINTFCDEBUG_TPITCH_ADDRESS(TileRegion),
                     Pitch);
    } while ((REG_RD32(RegisterBase, NV_PFB_TILE(TileRegion)) != REG_RD32(RegisterBase, NV_PGRAPH_TILE(TileRegion))) ||
             (REG_RD32(RegisterBase, NV_PFB_TSIZE(TileRegion)) != REG_RD32(RegisterBase, NV_PGRAPH_TSIZE(TileRegion))) ||
             ((REG_RD32(RegisterBase, NV_PFB_TLIMIT(TileRegion)) & ~0x3FFF) != (REG_RD32(RegisterBase, NV_PGRAPH_TLIMIT(TileRegion)) & ~0x3FFF)));

    // Z compression.
    if (MemType & D3DTILE_FLAGS_ZCOMPRESS)
    {
        ULONG zdata;

        // Initialize the ztag pool offset; there are 4 memory controllers.
        zdata = (ZTag / 4) | NV_PFB_ZCOMP_EN_TRUE;

        if (MemType & D3DTILE_FLAGS_Z32BITS)
            zdata |= NV_PFB_ZCOMP_MODE_32;

        do
        {
            HalGrIdle();

            REG_WR32(RegisterBase, NV_PFB_ZCOMP(TileRegion), zdata);
            REG_WR32(RegisterBase, NV_PGRAPH_ZCOMP(TileRegion), zdata);
            RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                         NV_IGRAPH_TC_MINTFCDEBUG_ZCOMP_ADDRESS(TileRegion), zdata);

        } while (REG_RD32(RegisterBase, NV_PFB_ZCOMP(TileRegion)) !=
                 REG_RD32(RegisterBase, NV_PGRAPH_ZCOMP(TileRegion)));

        if (ZOffset != 0)
        {
            do
            {
                ULONG zoffset;

                zoffset = ZOffset | TileRegion | NV_PFB_ZCOMP_OFFSET_EN_TRUE;

                HalGrIdle();

                REG_WR32(RegisterBase, NV_PFB_ZCOMP_OFFSET, zoffset);
                REG_WR32(RegisterBase, NV_PGRAPH_ZCOMP_OFFSET, zoffset);

            } while (REG_RD32(RegisterBase, NV_PFB_ZCOMP_OFFSET) !=
                     REG_RD32(RegisterBase, NV_PGRAPH_ZCOMP_OFFSET));
        }
    }

    // Resume graphics.
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH, dmapush);

    return TRUE;
}

// Address: 0x00194E2D
// Status: matching
BOOL
CMiniport::DestroyTile(
    ULONG TileRegion,
    ULONG ZOffset
    )
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;
    ULONG dmapush;

    TilingUpdateIdle(&dmapush);

    do
    {
        HalGrIdle();

        REG_WR32(RegisterBase, NV_PFB_TILE(TileRegion), NV_PFB_TILE_REGION_INVALID);
        REG_WR32(RegisterBase, NV_PGRAPH_TILE(TileRegion), NV_PFB_TILE_REGION_INVALID);
        RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                     NV_IGRAPH_TC_MINTFCDEBUG_TILE_ADDRESS(TileRegion),
                     NV_PFB_TILE_REGION_INVALID);
    } while (REG_RD32(RegisterBase, NV_PFB_TILE(TileRegion)) != REG_RD32(RegisterBase, NV_PGRAPH_TILE(TileRegion)));

    REG_WR32(RegisterBase, NV_PFB_ZCOMP(TileRegion), NV_PFB_ZCOMP_EN_FALSE);
    REG_WR32(RegisterBase, NV_PGRAPH_ZCOMP(TileRegion), NV_PFB_ZCOMP_EN_FALSE);
    RDI_REG_WR32(RegisterBase, NV_IGRAPH_TC_MINTFCDEBUG_SELECT,
                 NV_IGRAPH_TC_MINTFCDEBUG_ZCOMP_ADDRESS(TileRegion),
                 NV_PFB_ZCOMP_EN_FALSE);

    if (ZOffset != 0)
    {
        REG_WR32(RegisterBase, NV_PFB_ZCOMP_OFFSET, NV_PFB_ZCOMP_OFFSET_EN_FALSE);
        REG_WR32(RegisterBase, NV_PGRAPH_ZCOMP_OFFSET, NV_PFB_ZCOMP_OFFSET_EN_FALSE);
    }

    // Resume graphics.
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH, dmapush);

    return TRUE;
}

// Address: 0x00194EEF
// Status: matching
void
CMiniport::ShutdownEngines()
{
    BYTE *RegisterBase = (BYTE *)m_RegisterBase;

    // Blank the screen if we don't have a copy of the bits on the screen.
    if (AvGetSavedDataAddress() == NULL)
    {
        AvSendTVEncoderOption(RegisterBase, AV_OPTION_BLANK_SCREEN, TRUE, NULL);
    }

    for (INT TileRegion = 0; TileRegion < 8; TileRegion++)
    {
        DestroyTile(TileRegion, 1);
    }

    // Disable dma timeslicing.
    REG_WR32(RegisterBase, NV_PFIFO_DMA_TIMESLICE, 0);

    // Empty FIFO and runout.
    while (!(REG_RD32(RegisterBase, NV_PFIFO_CACHE1_STATUS) & NV_PFIFO_CACHE1_STATUS_LOW_MARK_EMPTY)
           || !(REG_RD32(RegisterBase, NV_PFIFO_RUNOUT_STATUS) & NV_PFIFO_RUNOUT_STATUS_LOW_MARK_EMPTY)
           || (REG_RD32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH) & NV_PFIFO_CACHE1_DMA_PUSH_STATE_BUSY))
    {
        ServiceFifoInterrupt();

        if (REG_RD32(RegisterBase, NV_PGRAPH_INTR))
            ServiceGrInterrupt();

        if (REG_RD32(RegisterBase, NV_PMC_INTR_0) & NV_PMC_INTR_0_PCRTC_PENDING)
            VBlank();
    }

    // Disable the dma pusher and wait until it is idle.
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH, 0);

    while (REG_RD32(RegisterBase, NV_PFIFO_CACHE1_DMA_PUSH) & NV_PFIFO_CACHE1_DMA_PUSH_STATE_BUSY)
        ;

    // Disable cache reassignment and pusher/puller access to both caches.
    REG_WR32(RegisterBase, NV_PFIFO_CACHES, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE0_PUSH0, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE0_PULL0, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PUSH0, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PULL0, 0);

    // Force a context switch to PRAMIN.
    HalFifoContextSwitch(NUM_FIFOS_NV20 - 1);

    // Zero FIFO get/put.
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PUT, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_GET, 0);

    // Flush all FIFOs.
    ULONG FifoReassign = REG_RD32(RegisterBase, NV_PFIFO_CACHES);
    ULONG FifoPush = REG_RD32(RegisterBase, NV_PFIFO_CACHE1_PUSH0);
    ULONG FifoPull = REG_RD32(RegisterBase, NV_PFIFO_CACHE1_PULL0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHES, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PUSH0, 0);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PULL0, 0);

    // Move each DMA get pointer to its put pointer to drop unfetched data.
    for (ULONG i = 0; i < NUM_FIFOS_NV20; i++)
    {
        if (m_HalInfo.FifoInUse)
        {
            REG_WR32(RegisterBase, (ULONG)(m_HalInfo.FifoContextAddr1 + (i * FC1_SIZE_NV20) + NV_RAMFC_DMA_GET),
                     REG_RD32(RegisterBase, (ULONG)(m_HalInfo.FifoContextAddr1 + (i * FC1_SIZE_NV20) + NV_RAMFC_DMA_PUT)));

            // Clear DMA_METHOD so the next dword is read as a command.
            REG_WR32(RegisterBase, (ULONG)(m_HalInfo.FifoContextAddr1 + (i * FC1_SIZE_NV20) + NV_RAMFC_DMA_METHOD), 0x0);
        }
    }

    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PULL0, FifoPull);
    REG_WR32(RegisterBase, NV_PFIFO_CACHE1_PUSH0, FifoPush);
    REG_WR32(RegisterBase, NV_PFIFO_CACHES, FifoReassign);

    REG_WR32(RegisterBase, NV_PFIFO_DMA, 0);

    // Disable all FIFO interrupts.
    REG_WR32(RegisterBase, NV_PFIFO_INTR_EN_0, 0);

    // Force an unload of the current channel.
    HalGrLoadChannelContext(NUM_FIFOS_NV20);

    REG_WR32(RegisterBase, NV_PFB_CFG0, m_HalInfo.FbSave0);
    REG_WR32(RegisterBase, NV_PFB_CFG1, m_HalInfo.FbSave1);

    REG_WR32(RegisterBase, NV_PMC_ENABLE, m_HalInfo.McSave);
    REG_WR32(RegisterBase, NV_PMC_INTR_EN_0, m_HalInfo.McSaveIntrEn0);

    // Remove the shutdown notification and disconnect the interrupt.
    HalRegisterShutdownNotification(&m_ShutdownRegistration, FALSE);

    KeDisconnectInterrupt(&m_InterruptObject);
}

} // namespace D3D
