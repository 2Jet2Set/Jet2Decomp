/* Buffer object: a voice that plays memory mapped through the buffer scatter/gather entries. */
#ifndef DSOUND_MCPBUF_H
#define DSOUND_MCPBUF_H

enum
{
    MCPX_DEFERREDCMD_BUFFER_RELEASERESOURCES,
    MCPX_DEFERREDCMD_BUFFER_POSITIONDELTA,
    MCPX_DEFERREDCMD_BUFFER_PLAY,
    MCPX_DEFERREDCMD_BUFFER_STOP,
    MCPX_DEFERREDCMD_BUFFER_COUNT
};

namespace DirectSound
{
    class CMcpxBuffer : public CMcpxVoiceClient
    {
        friend class CMcpxVoiceClient;

    protected:
        CDirectSoundBufferSettings *m_pSettings;
        LPSGEHEAPRUNMARKER m_pSgeHeapEntry;
        MCPX_DEFERRED_COMMAND m_aDeferredCommands[MCPX_DEFERREDCMD_BUFFER_COUNT];
        DWORD m_dwCachedPlayCursor;
        DWORD m_dwLastNotifyPosition;
        DWORD m_dwNextNotifyIndex;
        DWORD m_dwBufferBase;

    public:
        CMcpxBuffer(CMcpxAPU *pMcpxApu, CDirectSoundBufferSettings *pSettings);
        virtual ~CMcpxBuffer(void);

        HRESULT Initialize(void);

        HRESULT Play(DWORD dwFlags);
        HRESULT Stop(DWORD dwFlags);
        HRESULT GetStatus(LPDWORD pdwStatus);

        HRESULT SetBufferData(void);
        HRESULT ReleaseBufferData(BOOL fChanging);
        HRESULT SetLoopRegion(void);

        HRESULT GetCurrentPosition(LPDWORD pdwPlayCursor, LPDWORD pdwWriteCursor);
        HRESULT SetCurrentPosition(DWORD dwPlayCursor);

    protected:
        HRESULT AllocateBufferResources(void);
        void ReleaseBufferResources(void);

        void PlayFromCurrent(DWORD dwFlags);
        void PlayFromPosition(DWORD dwPosition, DWORD dwFlags);

        HRESULT MapInputBuffer(void);
        void MapEffectsBuffer(void);
        void MapBuffer(DWORD dwOffset);
        void UnmapBuffer(void);

        BOOL ScheduleDeferredCommand(DWORD dwCommand, REFERENCE_TIME rtTimeStamp, DWORD dwContext);
        void RemoveDeferredCommand(DWORD dwCommand);
        virtual void ServiceDeferredCommand(DWORD dwCommand, DWORD dwContext);

        void OnPositionDelta(void);
        void NotifyToPosition(DWORD dwPlayCursor, BOOL fSignal);
        void NotifyStop(void);

        virtual BOOL ServiceVoiceInterrupt(void);
    };
}

#endif
