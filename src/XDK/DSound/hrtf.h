/* The 3D position calculations: the listener, the sources and the algorithm that places a source with a pair
   of head related filters. */
#ifndef DSOUND_HRTF_H
#define DSOUND_HRTF_H

// What has to be calculated again when a 3D parameter changes.
#define MCPX_3DCALC_NORMPOS 0x00000001
#define MCPX_3DCALC_LEFTRIGHT 0x00000002
#define MCPX_3DCALC_DISTANCE 0x00000004
#define MCPX_3DCALC_DIRECTION 0x00000008
#define MCPX_3DCALC_CONEVOLUME 0x00000010
#define MCPX_3DCALC_FRONTREAR 0x00000020
#define MCPX_3DCALC_DOPPLER 0x00000040
#define MCPX_3DCALC_I3DL2SOURCE 0x00000080
#define MCPX_3DCALC_I3DL2LISTENER 0x00000100

// The parameters by the calculations they enter into.
#define DS3DPARAM_BUFFER_CONEANGLES (MCPX_3DCALC_CONEVOLUME)
#define DS3DPARAM_BUFFER_CONEORIENTATION (MCPX_3DCALC_DIRECTION | MCPX_3DCALC_CONEVOLUME)
#define DS3DPARAM_BUFFER_CONEOUTSIDEVOLUME (MCPX_3DCALC_CONEVOLUME)
#define DS3DPARAM_BUFFER_MAXDISTANCE (MCPX_3DCALC_DISTANCE)
#define DS3DPARAM_BUFFER_MINDISTANCE (MCPX_3DCALC_DISTANCE)
#define DS3DPARAM_BUFFER_POSITION (MCPX_3DCALC_NORMPOS | MCPX_3DCALC_LEFTRIGHT | MCPX_3DCALC_DISTANCE | MCPX_3DCALC_DIRECTION | MCPX_3DCALC_CONEVOLUME | MCPX_3DCALC_FRONTREAR | MCPX_3DCALC_DOPPLER | MCPX_3DCALC_I3DL2SOURCE)
#define DS3DPARAM_BUFFER_VELOCITY (MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_BUFFER_DISTANCEFACTOR (MCPX_3DCALC_FRONTREAR | MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_BUFFER_DOPPLERFACTOR (MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_BUFFER_ROLLOFFFACTOR (MCPX_3DCALC_DISTANCE)
#define DS3DPARAM_BUFFER_I3DL2 (MCPX_3DCALC_I3DL2SOURCE)
#define DS3DPARAM_BUFFER_MASK (DS3DPARAM_BUFFER_POSITION)

#define DS3DPARAM_LISTENER_DISTANCEFACTOR (MCPX_3DCALC_FRONTREAR | MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_LISTENER_DOPPLERFACTOR (MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_LISTENER_ROLLOFFFACTOR (MCPX_3DCALC_DISTANCE)
#define DS3DPARAM_LISTENER_ORIENTATION (MCPX_3DCALC_LEFTRIGHT | MCPX_3DCALC_DISTANCE | MCPX_3DCALC_FRONTREAR)
#define DS3DPARAM_LISTENER_POSITION (DS3DPARAM_BUFFER_POSITION)
#define DS3DPARAM_LISTENER_VELOCITY (MCPX_3DCALC_DOPPLER)
#define DS3DPARAM_LISTENER_I3DL2 (MCPX_3DCALC_I3DL2SOURCE | MCPX_3DCALC_I3DL2LISTENER)
#define DS3DPARAM_LISTENER_MASK (DS3DPARAM_LISTENER_POSITION)

// A 31-tap filter of 8-bit coefficients and the delay between the ears.
typedef struct FIRFILTER8
{
    BYTE Coeff[31];
    BYTE Delay;
} FIRFILTER8, *LPFIRFILTER8;

typedef const FIRFILTER8 *LPCFIRFILTER8;

typedef struct HRTFFILTERPAIR
{
    LPCFIRFILTER8 pLeftFilter;
    LPCFIRFILTER8 pRightFilter;
} HRTFFILTERPAIR, *LPHRTFFILTERPAIR;

typedef struct DS3DSOURCEPARAMS
{
    DS3DBUFFER HrtfParams;
    DSI3DL2BUFFER I3dl2Params;
    DWORD dwParameterMask;
} DS3DSOURCEPARAMS, *LPDS3DSOURCEPARAMS;

typedef struct DS3DLISTENERPARAMS
{
    DS3DLISTENER HrtfParams;
    DSI3DL2LISTENER I3dl2Params;
    DWORD dwParameterMask;
} DS3DLISTENERPARAMS, *LPDS3DLISTENERPARAMS;

// Where a source is from the listener.
typedef struct HRTFSOURCE
{
    D3DVECTOR vNormPos;
    D3DVECTOR vPDot;
    double dMagPos;
    FLOAT flAzimuth;
    FLOAT flElevation;
    FLOAT flThetaS;
} HRTFSOURCE, *LPHRTFSOURCE;

// The part of the calculation that is applied to the voice.
typedef struct HRTFVOICE
{
    LONG lDistanceVolume;
    LONG lConeVolume;
    LONG lFrontVolume;
    LONG lRearVolume;
    LONG lDopplerPitch;
    HRTFFILTERPAIR FilterPair;
} HRTFVOICE, *LPHRTFVOICE;

namespace DirectSound
{
    class CHrtfSource;

    typedef void (__stdcall *LPFNHRTFCALC)(CHrtfSource *pSource);
    typedef void (__stdcall *LPFNGETHRTFFILTERPAIR)(FLOAT flAzimuth, FLOAT flElevation, BOOL fSurround, LPHRTFFILTERPAIR pFilterPair);

    class CHrtfListener
    {
        friend class CFullHrtfSource;
        friend class CHrtfSource;

    protected:
        const DS3DLISTENER &m_3dParams;
        D3DVECTOR m_vNormOrient;
        BYTE m_fSurround;

    public:
        CHrtfListener(const DS3DLISTENER &Params);

        void Calculate3d(DWORD dwParameterMask);
    };

    class CHrtfSource
    {
        friend class CFullHrtfSource;

    public:
        HRTFSOURCE m_3dData;
        HRTFVOICE m_3dVoiceData;

    protected:
        const CHrtfListener &m_Listener;
        const DS3DSOURCEPARAMS &m_3dParams;

    private:
        static const HRTFSOURCE m_Default3dData;
        static const HRTFVOICE m_Default3dVoiceData;
        static LPFNHRTFCALC m_apfnCalculate[7];
        static LPFNGETHRTFFILTERPAIR m_pfnGetFilterPair;

    public:
        CHrtfSource(const CHrtfListener &Listener, const DS3DSOURCEPARAMS &Params);

        static void SetAlgorithm_FullHrtf(void);

        void Calculate3d(DWORD dwParameterMask);
        void GetHrtfFilterPair(void);
    };

    class CFullHrtfSource
    {
        friend class CHrtfSource;

    public:
        static void GetHrtfFilterPair(FLOAT flAzimuth, FLOAT flElevation, BOOL fSurround, LPHRTFFILTERPAIR pFilterPair);

    protected:
        static void CalcNormPos(CHrtfSource *pSource);
        static void CalcLeftRightGains(CHrtfSource *pSource);
        static void CalcDistanceVolume(CHrtfSource *pSource);
        static void CalcDirection(CHrtfSource *pSource);
        static void CalcConeVolume(CHrtfSource *pSource);
        static void CalcFrontRearGains(CHrtfSource *pSource);
        static void CalcDoppler(CHrtfSource *pSource);
    };

    __inline void CHrtfSource::SetAlgorithm_FullHrtf(void)
    {
        m_apfnCalculate[0] = CFullHrtfSource::CalcNormPos;
        m_apfnCalculate[1] = CFullHrtfSource::CalcLeftRightGains;
        m_apfnCalculate[2] = CFullHrtfSource::CalcDistanceVolume;
        m_apfnCalculate[3] = CFullHrtfSource::CalcDirection;
        m_apfnCalculate[4] = CFullHrtfSource::CalcConeVolume;
        m_apfnCalculate[5] = CFullHrtfSource::CalcFrontRearGains;
        m_apfnCalculate[6] = CFullHrtfSource::CalcDoppler;
        m_pfnGetFilterPair = CFullHrtfSource::GetHrtfFilterPair;
    }

    __inline void CHrtfSource::GetHrtfFilterPair(void)
    {
        m_pfnGetFilterPair(m_3dData.flAzimuth, m_3dData.flElevation, m_Listener.m_fSurround, &m_3dVoiceData.FilterPair);
    }
}

#endif
