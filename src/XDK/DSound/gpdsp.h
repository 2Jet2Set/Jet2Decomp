/* Global processor (GP) manager: the effects image and the block of commands the DSP takes from the host. */
#ifndef DSOUND_GPDSP_H
#define DSOUND_GPDSP_H

// Where things lie in the global processor's scratch memory
#define MCPX_GLOBAL_PROC_SCRATCH_SIZE 0x8000
#define DSP_COMMANDBLOCK_SCRATCHOFFSET 2048
#define DSP_FX_DELAY_DATA_SCRATCHOFFSET 0xC000

// Where the effects' state begins in the DSP's X memory
#define DSP_FX_STATE_XMEMORY_BASE_OFFSET 512

#define BIT_H2DCB_COMMAND_LOAD_CODE 1
#define BIT_H2DCB_COMMAND_LOAD_XRAM_STATE 2

typedef struct HOST_TO_DSP_COMMANDBLOCK
{
    DWORD dwOffset;
    DWORD dwCodeLength;
    DWORD dwStateOffset;
    DWORD dwStateLength;
    DWORD dwCommandFlags;
    DWORD dwDspStatus;
} HOST_TO_DSP_COMMANDBLOCK, *PHOST_TO_DSP_COMMANDBLOCK;

namespace DirectSound
{
    // The program the global processor runs until an effects image is loaded
    class CMcpxDspImage
    {
    public:
        CMcpxDspImage(void);

        void Initialize(void);

        PVOID GetLoader(void);
        ULONG GetLoaderSize(void);

    protected:
        PVOID m_pLoader;
        ULONG m_uLoaderSize;
    };

    __inline CMcpxDspImage::CMcpxDspImage(void)
        : m_pLoader(NULL),
          m_uLoaderSize(0)
    {
    }

    __inline PVOID CMcpxDspImage::GetLoader(void)
    {
        return m_pLoader;
    }

    __inline ULONG CMcpxDspImage::GetLoaderSize(void)
    {
        return m_uLoaderSize;
    }

    class CMcpxGPDspManager
    {
    public:
        CMcpxGPDspManager(void);
        ~CMcpxGPDspManager(void);

        void Initialize(void);

        void AC3SetOutputBuffer(PMCPX_ALLOC_CONTEXT pMem, ULONG uNumOfPages);
        void SetMultipassBuffer(PMCPX_ALLOC_CONTEXT pMem, ULONG uNumOfPages);

        HRESULT DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPDSEFFECTIMAGEDESC *ppImageDesc);
        HRESULT SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags);
        HRESULT GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize);
        HRESULT GetEffectMap(DWORD dwEffectIndex, LPCDSEFFECTMAP *ppEffectMap);
        void CommitChanges(DWORD dwScratchOffset, DWORD dwDataSize);
        void RestoreCommandBlock(void);

    protected:
        HRESULT ParseEffectImageInfo(LPCVOID pvImageBuffer);

    private:
        ULONG m_uAC3BufferOffset;
        ULONG m_uMultipassBufferOffset;
        CMcpxDspScratchDma *m_pScratchDma;
        CMcpxDspImage *m_pDspImage;
        ULONG m_uPMemOffset;
        ULONG m_uPMemMaxSize;
        DWORD m_dwCurrentLowestScratchOffset;
        DWORD m_dwStateSizeToCommit;
        LPDSEFFECTIMAGEDESC m_pFxDescriptor;
        HOST_TO_DSP_COMMANDBLOCK m_InitialCmdBlock;
    };
}

#endif
