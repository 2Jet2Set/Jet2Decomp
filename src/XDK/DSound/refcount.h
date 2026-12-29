/* Reference counted base class. */
#ifndef DSOUND_REFCOUNT_H
#define DSOUND_REFCOUNT_H

namespace DirectSound
{
    class CRefCount
    {
    protected:
        DWORD m_dwRefCount;

    public:
        CRefCount(DWORD dwInitialRefCount = 1);
        virtual ~CRefCount(void);

        virtual DWORD __stdcall AddRef(void);
        virtual DWORD __stdcall Release(void);
    };

    __inline CRefCount::CRefCount(DWORD dwInitialRefCount)
        : m_dwRefCount(dwInitialRefCount)
    {
    }

    __inline CRefCount::~CRefCount(void)
    {
    }

    __inline DWORD CRefCount::AddRef(void)
    {
        return ++m_dwRefCount;
    }

    __inline DWORD CRefCount::Release(void)
    {
        if(m_dwRefCount > 0)
        {
            if(!--m_dwRefCount)
            {
                delete this;
                return 0;
            }
        }

        return m_dwRefCount;
    }

    template <class type> type *__AddRef(type *p)
    {
        if(p)
        {
            p->AddRef();
        }

        return p;
    }
}

#define ADDREF(p) \
    DirectSound::__AddRef(p)
#define RELEASE(p) \
    { if(p) { (p)->Release(); (p) = NULL; } }

#endif
