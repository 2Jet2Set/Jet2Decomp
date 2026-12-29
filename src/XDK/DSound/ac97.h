/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   The AC'97 device: the registers of the codec and of the audio interface (ACI) that feeds it, the device and
   its two channels, analog and digital. */
#ifndef DSOUND_AC97_H
#define DSOUND_AC97_H

// Memory-mapped registers
#define AC97_BASE 0xFEC00000
#define ACI_BASE 0xFEC00100

// The bus master of each channel
#define X_BL_BASE 0x0000
#define AO_BL_BASE 0x0010
#define SO_BL_BASE 0x0070

#define X_CUR_IDX 0x0004
#define X_LST_IDX 0x0005
#define X_STATUS 0x0006
#define X_CUR_POS 0x0008
#define X_CTRL 0x000B
#define X_STWD 0x000C

#define X_STATUS_DCH 0x0001
#define X_STATUS_BCI 0x0008

#define X_CTRL_RPBM 0x01
#define X_CTRL_RBMR 0x02
#define X_CTRL_LVBIE 0x04
#define X_CTRL_FEIE 0x08
#define X_CTRL_IOCE 0x10

// Global control and status
#define GLB_CTRL 0x002C
#define GLB_CTRL_COLD 0x00000002
#define GLB_CTRL_WARM 0x00000004
#define GLB_CTRL_ACSD 0x00000008

#define GLB_STATUS 0x0030
#define GLB_STATUS_GPINT 0x00000001
#define GLB_STATUS_SOINT 0x00000010
#define GLB_STATUS_AOINT 0x00000040
#define GLB_STATUS_PCR 0x00000100

#define AC97_SEM4 0x0034
#define AC97_SEM4_OWNED 0x01

// The codec's registers, as indices of words
typedef enum
{
    AC97REG_RESET = 0x00,
    AC97REG_FRONT_VOLUME = 0x01,
    AC97REG_HEADPHONE_VOLUME = 0x02,
    AC97REG_MONOOUT_VOLUME = 0x03,
    AC97REG_MASTER_TONE = 0x04,
    AC97REG_PCBEEP_VOLUME = 0x05,
    AC97REG_PHONE_VOLUME = 0x06,
    AC97REG_MIC_VOLUME = 0x07,
    AC97REG_LINE_IN_VOLUME = 0x08,
    AC97REG_CD_VOLUME = 0x09,
    AC97REG_VIDEO_VOLUME = 0x0A,
    AC97REG_AUX_VOLUME = 0x0B,
    AC97REG_PCM_OUT_VOLUME = 0x0C,
    AC97REG_RECORD_SELECT = 0x0D,
    AC97REG_RECORD_GAIN = 0x0E,
    AC97REG_RECORD_GAIN_MIC = 0x0F,
    AC97REG_GENERAL = 0x10,
    AC97REG_3D_CTRL = 0x11,
    AC97REG_RESERVED0 = 0x12,
    AC97REG_POWERDOWN = 0x13,
    AC97REG_EXT_AUDIO_ID = 0x14,
    AC97REG_EXT_AUDIO_CTRL = 0x15,
    AC97REG_FRONT_RATE = 0x16,
    AC97REG_SURR_RATE = 0x17,
    AC97REG_LFE_RATE = 0x18,
    AC97REG_LR_RATE = 0x19,
    AC97REG_MIC_RATE = 0x1A,
    AC97REG_6CH_VOL_CLFE = 0x1B,
    AC97REG_6CH_VOL_SURR = 0x1C,
    AC97REG_RESERVED1 = 0x1D,
    AC97REG_EXT_MODEM_ID = 0x1E,
    AC97REG_EXT_MODEM_CTRL = 0x1F,
    AC97REG_LINE1_RATE = 0x20,
    AC97REG_LINE2_RATE = 0x21,
    AC97REG_HANDSET_RATE = 0x22,
    AC97REG_LINE1_LEVEL = 0x23,
    AC97REG_LINE2_LEVEL = 0x24,
    AC97REG_HANDSET_LEVEL = 0x25,
    AC97REG_GPIO_CONFIG = 0x26,
    AC97REG_GPIO_POLARITY = 0x27,
    AC97REG_GPIO_STICKY = 0x28,
    AC97REG_GPIO_WAKEUP = 0x29,
    AC97REG_GPIO_STATUS = 0x2A,
    AC97REG_MISC_MODEM_CTRL = 0x2B,
    AC97REG_RESERVED2 = 0x2C,
    AC97REG_VENDOR_RESERVED0 = 0x2D,
    AC97REG_VENDOR_RESERVED1 = 0x2E,
    AC97REG_VENDOR_RESERVED2 = 0x2F,
    AC97REG_VENDOR_RESERVED3 = 0x30,
    AC97REG_VENDOR_RESERVED4 = 0x31,
    AC97REG_VENDOR_RESERVED5 = 0x32,
    AC97REG_VENDOR_RESERVED6 = 0x33,
    AC97REG_VENDOR_RESERVED7 = 0x34,
    AC97REG_VENDOR_RESERVED8 = 0x35,
    AC97REG_VENDOR_RESERVED9 = 0x36,
    AC97REG_VENDOR_RESERVED10 = 0x37,
    AC97REG_VENDOR_RESERVED11 = 0x38,
    AC97REG_VENDOR_RESERVED12 = 0x39,
    AC97REG_VENDOR_RESERVED13 = 0x3A,
    AC97REG_VENDOR_RESERVED14 = 0x3B,
    AC97REG_VENDOR_RESERVED15 = 0x3C,
    AC97REG_VENDOR_RESERVED16 = 0x3D,
    AC97REG_VENDOR_ID1 = 0x3E,
    AC97REG_VENDOR_ID2 = 0x3F,
    AC97REG_INVALID = 0x40
} AC97REGISTER;

#define AC97REG_PCS_FULL_POWER 0x0000

// Entries of a channel's list of physical regions
#define ACIPRDL_ENTRY_COUNT 32
#define ACIPRDL_ENTRY_MASK (ACIPRDL_ENTRY_COUNT - 1)

typedef struct ACIPRD
{
    DWORD dwPhysicalAddress;
    DWORD wLength : 16;
    DWORD wReserved : 14;
    BOOL fBufferUnderrunPolicy : 1;
    BOOL fInterruptOnCompletion : 1;
} ACIPRD, *LPACIPRD;

// Bytes of a sample in the device's one format
#define AC97_SAMPLE_BYTES 2

typedef enum
{
    AC97_CHANNELTYPE_ANALOG,
    AC97_CHANNELTYPE_DIGITAL,
    AC97_CHANNELTYPE_COUNT
} AC97CHANNELTYPE;

typedef void (CALLBACK *LPFNAC97CHANNELCALLBACK)(LPVOID pvContext);

// The device calls the channels from the interrupt itself and not from a DPC.
#define AC97_OBJECTF_DIRECTISR 0x00000001

#define AC97CHANNEL_OBJECTF_STREAM 0x00000001
#define AC97CHANNEL_OBJECTF_DISCONTINUITY 0x00000002

// Output modes of the digital channel
#define DSAC97_MODE_PCM 0x02000000
#define DSAC97_MODE_ENCODED 0x02000002
#define DSAC97_MODE_DEFAULT DSAC97_MODE_PCM

namespace DirectSound
{
    class CAc97Channel;

    class CAc97Device
    {
        friend class CAc97Channel;

    public:
        static const WAVEFORMATEX m_wfxFormat;
        static const DWORD m_dwAc97RegisterBase;
        static const DWORD m_dwAciRegisterBase;
        static CAc97Device *m_pDevice;

        CAc97Channel *m_apChannels[AC97_CHANNELTYPE_COUNT];

    protected:
        DWORD m_dwFlags;
        static KINTERRUPT m_Interrupt;
        HAL_SHUTDOWN_REGISTRATION m_HalShutdownData;
        KDPC m_dpc;
        BYTE m_abPendingBufferCompletions[AC97_CHANNELTYPE_COUNT][2];

    public:
        CAc97Device(void);
        ~CAc97Device(void);

        HRESULT Initialize(DWORD dwFlags = 0);
        void Terminate(void);

        HRESULT CreateChannel(AC97CHANNELTYPE nChannelType, CAc97Channel **ppChannel = NULL);
        void ReleaseChannel(CAc97Channel *pChannel);
        void ReleaseChannel(AC97CHANNELTYPE nChannelType);

    protected:
        BOOL CodecReady(void);
        HRESULT PowerUp(void);

        DWORD ServiceAciInterrupt(void);
        void ServiceAciInterruptDpc(void);
        void SynchronizeAciInterrupt(void);
        DWORD GetInterruptStatus(void);

        static BOOL AcquireCodecSemaphore(void);

        static BYTE PeekRegister8(DWORD dwRegister);
        static void PokeRegister8(DWORD dwRegister, BYTE bValue);
        static WORD PeekRegister16(DWORD dwRegister);
        static void PokeRegister16(DWORD dwRegister, WORD wValue);
        static DWORD PeekRegister32(DWORD dwRegister);
        static void PokeRegister32(DWORD dwRegister, DWORD dwValue);

        static BYTE PeekAciRegister8(DWORD dwRegister);
        static void PokeAciRegister8(DWORD dwRegister, BYTE bValue);
        static WORD PeekAciRegister16(DWORD dwRegister);
        static void PokeAciRegister16(DWORD dwRegister, WORD wValue);
        static DWORD PeekAciRegister32(DWORD dwRegister);
        static void PokeAciRegister32(DWORD dwRegister, DWORD dwValue);

        static BOOL PokeAc97Register(AC97REGISTER nRegister, WORD wValue);
        static void WaitRegisterRetry(void);

    private:
        static BOOLEAN AciInterruptServiceRoutine(PKINTERRUPT pInterrupt, LPVOID pvContext);
        static void AciInterruptDpcHandler(PKDPC pdpc, LPVOID pvDeferredContext, LPVOID pvSystemArgument1, LPVOID pvSystemArgument2);
        static void AciShutdownNotifier(PHAL_SHUTDOWN_REGISTRATION pHalShutdownData);
        static BOOLEAN AciSynchronizationRoutine(LPVOID pvContext);
    };

    __inline BYTE CAc97Device::PeekRegister8(DWORD dwRegister)
    {
        return *(LPBYTE)dwRegister;
    }

    __inline void CAc97Device::PokeRegister8(DWORD dwRegister, BYTE bValue)
    {
        *(LPBYTE)dwRegister = bValue;
    }

    __inline WORD CAc97Device::PeekRegister16(DWORD dwRegister)
    {
        return *(LPWORD)dwRegister;
    }

    __inline void CAc97Device::PokeRegister16(DWORD dwRegister, WORD wValue)
    {
        *(LPWORD)dwRegister = wValue;
    }

    __inline DWORD CAc97Device::PeekRegister32(DWORD dwRegister)
    {
        return *(LPDWORD)dwRegister;
    }

    __inline void CAc97Device::PokeRegister32(DWORD dwRegister, DWORD dwValue)
    {
        *(LPDWORD)dwRegister = dwValue;
    }

    __inline BYTE CAc97Device::PeekAciRegister8(DWORD dwRegister)
    {
        return PeekRegister8(ACI_BASE + dwRegister);
    }

    __inline void CAc97Device::PokeAciRegister8(DWORD dwRegister, BYTE bValue)
    {
        PokeRegister8(ACI_BASE + dwRegister, bValue);
    }

    __inline WORD CAc97Device::PeekAciRegister16(DWORD dwRegister)
    {
        return PeekRegister16(ACI_BASE + dwRegister);
    }

    __inline void CAc97Device::PokeAciRegister16(DWORD dwRegister, WORD wValue)
    {
        PokeRegister16(ACI_BASE + dwRegister, wValue);
    }

    __inline DWORD CAc97Device::PeekAciRegister32(DWORD dwRegister)
    {
        return PeekRegister32(ACI_BASE + dwRegister);
    }

    __inline void CAc97Device::PokeAciRegister32(DWORD dwRegister, DWORD dwValue)
    {
        PokeRegister32(ACI_BASE + dwRegister, dwValue);
    }

    __inline void CAc97Device::WaitRegisterRetry(void)
    {
        KeStallExecutionProcessor(20);
    }

    class CAc97Channel
    {
        friend class CAc97Device;

    public:
        static const DWORD m_adwRegisterOffsets[AC97_CHANNELTYPE_COUNT];
        static const DWORD m_dwSilenceSize;

        const AC97CHANNELTYPE m_nChannelType;
        DWORD m_dwPosition;

    protected:
        CAc97Device *m_pDevice;
        DWORD m_dwFlags;
        LPFNAC97CHANNELCALLBACK m_pfnCallback;
        LPVOID m_pvCallbackContext;
        LPACIPRD m_pPrdl;
        DWORD m_dwPrdlAddress;
        LPVOID m_pvSilence;
        BYTE m_bPrdCount;
        BYTE m_bCurrentPrd;
        DWORD m_dwMode;
        DWORD m_dwLastPosition;

    public:
        CAc97Channel(CAc97Device *pDevice, AC97CHANNELTYPE nChannelType);
        ~CAc97Channel(void);

        HRESULT Initialize(DWORD dwFlags = 0, LPFNAC97CHANNELCALLBACK pfnCallback = NULL, LPVOID pvContext = NULL);
        void Terminate(void);
        void Release(void);

        void AttachPacket(DWORD dwBufferAddress, DWORD dwBufferSize);

        void Run(DWORD dwPosition = -1);
        void Pause(void);
        void Flush(BOOL fResetPosition = TRUE);
        void Reset(void);

        void SetMode(DWORD dwMode);

    protected:
        void SetPosition(DWORD dwPosition);
        void ServiceInterrupt(void);
        void SetPrdIndeces(BYTE bCurrentPrd, BYTE bPrdCount, BOOL fApplyCurrent, BOOL fApplyLast);

        BYTE PeekAciRegister8(DWORD dwRegister);
        void PokeAciRegister8(DWORD dwRegister, BYTE bValue);
        WORD PeekAciRegister16(DWORD dwRegister);
        void PokeAciRegister16(DWORD dwRegister, WORD wValue);
        DWORD PeekAciRegister32(DWORD dwRegister);
        void PokeAciRegister32(DWORD dwRegister, DWORD dwValue);
    };

    __inline CAc97Channel::CAc97Channel(CAc97Device *pDevice, AC97CHANNELTYPE nChannelType)
        : m_nChannelType(nChannelType)
    {
        m_dwMode = DSAC97_MODE_DEFAULT;
        m_pDevice = pDevice;
    }

    __inline CAc97Channel::~CAc97Channel(void)
    {
        Terminate();
    }

    __inline void CAc97Channel::Release(void)
    {
        m_pDevice->ReleaseChannel(this);
    }

    __inline BYTE CAc97Channel::PeekAciRegister8(DWORD dwRegister)
    {
        return m_pDevice->PeekAciRegister8(dwRegister + m_adwRegisterOffsets[m_nChannelType]);
    }

    __inline void CAc97Channel::PokeAciRegister8(DWORD dwRegister, BYTE bValue)
    {
        m_pDevice->PokeAciRegister8(dwRegister + m_adwRegisterOffsets[m_nChannelType], bValue);
    }

    __inline WORD CAc97Channel::PeekAciRegister16(DWORD dwRegister)
    {
        return m_pDevice->PeekAciRegister16(dwRegister + m_adwRegisterOffsets[m_nChannelType]);
    }

    __inline void CAc97Channel::PokeAciRegister16(DWORD dwRegister, WORD wValue)
    {
        m_pDevice->PokeAciRegister16(dwRegister + m_adwRegisterOffsets[m_nChannelType], wValue);
    }

    __inline DWORD CAc97Channel::PeekAciRegister32(DWORD dwRegister)
    {
        return m_pDevice->PeekAciRegister32(dwRegister + m_adwRegisterOffsets[m_nChannelType]);
    }

    __inline void CAc97Channel::PokeAciRegister32(DWORD dwRegister, DWORD dwValue)
    {
        m_pDevice->PokeAciRegister32(dwRegister + m_adwRegisterOffsets[m_nChannelType], dwValue);
    }
}

#endif
