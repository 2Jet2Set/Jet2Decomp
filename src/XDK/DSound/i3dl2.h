/* I3DL2 reverb: the listener's environment, as the parameters of the effect that plays it, and the sources'
   levels in it. */
#ifndef DSOUND_I3DL2_H
#define DSOUND_I3DL2_H

#define RVB_MAXSMALLSIZE 2.5f
#define RVB_BASESIZE 0.8f
#define RVB_HW_SHORTREVERBS 4
#define RVB_HW_LONGREVERBS 2
#define RVB_HW_REFLECTIONS 4

typedef const DSI3DL2LISTENER &REFDSI3DL2LISTENER;
typedef const DSI3DL2BUFFER &REFDSI3DL2BUFFER;

// The levels of one source and the words of its two filters.
typedef struct I3DL2SOURCE
{
    LONG lDirect;
    LONG lDirectHF;
    LONG lSource;
    LONG lSourceHF;
    INT nDirectIir;
    INT nReverbIir;
} I3DL2SOURCE, *LPI3DL2SOURCE;

namespace DirectSound
{
    class CI3dl2Listener
    {
        friend class CI3dl2Source;

    protected:
        REFDSI3DL2LISTENER m_I3dl2Params;
        DSFX_I3DL2REVERB_PARAMS m_I3dl2Data;

    private:
        static const FLOAT m_flScale16;
        static const FLOAT m_flScale23;
        static const DWORD m_dwSamplesPerSec;
        static const FLOAT m_aflReflectionData[RVB_HW_REFLECTIONS][5];
        static const FLOAT m_aflShortReverbInputFactor[RVB_HW_SHORTREVERBS][2];
        static const FLOAT m_aflShortReverbFeedbackDelay[4];
        static const FLOAT m_aflLongReverbInputDelay[RVB_HW_LONGREVERBS][4];

        enum
        {
            MainDelayLineID = 0,
            ReflectionDelayLineID = 4,
            ShortReverbDelayLineID = 8,
            LongReverbDelayLineID = 12
        };

        enum
        {
            InputIIR = 0,
            MainDelayLineLongReverbIIR = 1,
            ShortReverbIIR = 4,
            LongReverbIIR = 8
        };

    public:
        CI3dl2Listener(REFDSI3DL2LISTENER Params);

        void Initialize(void);
        void CalculateI3dl2(void);

    private:
        void SetSize(FLOAT flSize);
        void SetInputFilter(LONG lGainHF, FLOAT flHFReference);
        void SetReflectionsGain(FLOAT flGain);
        void SetReflectionsDelay(FLOAT flDelay);
        void SetReverbGain(FLOAT flGain);
        void SetReverbDelay(FLOAT flDelay);
        void SetDecayTimes(FLOAT flDecayTime, FLOAT flDecayHFRatio, FLOAT flHFReference);
        void SetDiffusion(FLOAT flDiffusion);
        void SetDecayFilter(LPDSFX_I3DL2REVERB_IIR pIir, DWORD dwDelay, FLOAT flDecayTime, FLOAT flDecayHFRatio, FLOAT flHFReference);
        void Get1PoleLoPass(LONG lGain, LONG lGainHF, FLOAT flHFReference, FLOAT flSamplesPerSec, FLOAT *pflA, FLOAT *pflB);
    };

    class CI3dl2Source
    {
    public:
        I3DL2SOURCE m_I3dl2Data;

    protected:
        const CI3dl2Listener &m_Listener;
        REFDSI3DL2BUFFER m_I3dl2Params;

    private:
        static const I3DL2SOURCE m_DefaultI3dl2Data;

    public:
        CI3dl2Source(const CI3dl2Listener &Listener, REFDSI3DL2BUFFER Params);

        void CalculateI3dl2(FLOAT flDistance);

    private:
        INT Get1PoleLoPass(LONG lGain, LONG lGainHF, FLOAT flHFReference, FLOAT flSamplesPerSec);
    };
}

#endif
