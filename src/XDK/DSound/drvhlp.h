/* Helpers of the driver code: the interrupt level and the floating point state. */
#ifndef DSOUND_DRVHLP_H
#define DSOUND_DRVHLP_H

namespace DirectSound
{
    // Raises to DISPATCH_LEVEL, unless it is there already, and lowers again.
    class CIrql
    {
    private:
        KIRQL m_irql;
        BOOL m_fRaised;

    public:
        CIrql(void);

        void Raise(void);
        void Lower(void);
    };

    __inline CIrql::CIrql(void)
    {
        m_fRaised = FALSE;
    }

    __inline void CIrql::Raise(void)
    {
        if(m_fRaised = (KeGetCurrentIrql() < DISPATCH_LEVEL))
        {
            m_irql = KfRaiseIrql(DISPATCH_LEVEL);
        }
    }

    __inline void CIrql::Lower(void)
    {
        if(m_fRaised)
        {
            KfLowerIrql(m_irql);
            m_fRaised = FALSE;
        }
    }

    class CAutoIrql : public CIrql
    {
    public:
        CAutoIrql(void);
        ~CAutoIrql(void);
    };

    __inline CAutoIrql::CAutoIrql(void)
    {
        Raise();
    }

    __inline CAutoIrql::~CAutoIrql(void)
    {
        Lower();
    }

    // Saves the floating point state of the thread a DPC interrupted.
    class CFpState
    {
    private:
        static DWORD m_dwRefCount;
        static KFLOATING_SAVE m_fps;

    public:
        void Save(void);
        void Restore(void);
    };

    __inline void CFpState::Save(void)
    {
        if(KeIsExecutingDpc())
        {
            if(!m_dwRefCount++)
            {
                KeSaveFloatingPointState(&m_fps);
            }
        }
    }

    __inline void CFpState::Restore(void)
    {
        if(KeIsExecutingDpc())
        {
            if(!--m_dwRefCount)
            {
                KeRestoreFloatingPointState(&m_fps);
            }
        }
    }

    class CAutoFpState : private CFpState
    {
    public:
        CAutoFpState(void);
        ~CAutoFpState(void);
    };

    __inline CAutoFpState::CAutoFpState(void)
    {
        Save();
    }

    __inline CAutoFpState::~CAutoFpState(void)
    {
        Restore();
    }
}

#define AutoIrql() \
    DirectSound::CAutoIrql __AutoIrql
#define AutoFpState() \
    DirectSound::CAutoFpState __AutoFpState

#endif
