// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound I3DL2 reverb: the listener's environment as the parameters of the
   effect that plays it, and the levels of each source in it. */
#include "dsoundi.h"

using namespace DirectSound;

#define ftoi(x) Math::FloatToLong(x)

// Hundredths of a decibel to a factor.
// Address: 0x001A623A
// Status: matching
static FLOAT mBToLinear(LONG lVolume)
{
    CHECKRANGE(lVolume, DSBVOLUME_MIN, DSBVOLUME_MAX);

    return ds_alog((FLOAT)lVolume / 2000.0f);
}

// Address: 0x001B9F48
const FLOAT CI3dl2Listener::m_flScale23 = 8388608.0f;
// Address: 0x001B9F4C
const FLOAT CI3dl2Listener::m_flScale16 = 65536.0f;

// Of each reflection: its gain, a factor nothing here reads, the share of the reverb delay ahead of it, and its
// feedback delay as a constant and a factor of the reverb delay.
// Address: 0x001B9F50
const FLOAT CI3dl2Listener::m_aflReflectionData[RVB_HW_REFLECTIONS][5] =
{
    { 0.57f, -0.40f, 0.1052f, 0.003651f, 0.2469f },
    { 0.52f, 0.40f, 0.0673f, 0.003515f, 0.2209f },
    { 0.54f, -0.40f, 0.1737f, 0.003673f, 0.2311f },
    { 0.60f, -0.40f, 0.2404f, 0.003946f, 0.2608f }
};

// Address: 0x001B9FA0
const FLOAT CI3dl2Listener::m_aflShortReverbInputFactor[RVB_HW_SHORTREVERBS][2] =
{
    { 1.0f, -1.0f },
    { -1.0f, 1.0f },
    { 1.0f, 1.0f },
    { -1.0f, -1.0f }
};

// Address: 0x001B9FC0
const FLOAT CI3dl2Listener::m_aflShortReverbFeedbackDelay[4] =
{
    0.058005f, 0.070295f, 0.085238f, 0.103288f
};

// Address: 0x001B9FD0
const FLOAT CI3dl2Listener::m_aflLongReverbInputDelay[RVB_HW_LONGREVERBS][4] =
{
    { 0.040023f, 0.288186f, 0.603764f, 0.851905f },
    { 0.021224f, 0.375420f, 0.623583f, 0.759229f }
};

const DWORD CI3dl2Listener::m_dwSamplesPerSec = 24000;

// Address: 0x001A626C
// Status: matching
CI3dl2Listener::CI3dl2Listener(REFDSI3DL2LISTENER Params)
    : m_I3dl2Params(Params)
{
}

// Address: 0x001A6277
// Status: matching
void CI3dl2Listener::SetSize(FLOAT flSize)
{
    FLOAT flSizeFactor;
    int i;
    int j;
    FLOAT f;
    DWORD dw;

    if(flSize < RVB_MAXSMALLSIZE)
    {
        flSizeFactor = (flSize - RVB_BASESIZE) / (RVB_MAXSMALLSIZE - RVB_BASESIZE);
    }
    else
    {
        flSizeFactor = 1.0f;
    }

    for(i = 0; i < 4; i++)
    {
        for(j = 0; j < RVB_HW_LONGREVERBS; j++)
        {
            f = m_aflLongReverbInputDelay[j][i] * flSizeFactor * m_dwSamplesPerSec;
            dw = ftoi(f);

            m_I3dl2Data.dwLongReverbInputDelay[2 * i + j] = dw;
        }
    }

    m_I3dl2Data.dwLongReverbFeedbackDelay = ftoi(flSizeFactor * m_dwSamplesPerSec);
}

// Address: 0x001A662E
// Status: matching
void CI3dl2Listener::SetInputFilter(LONG lGainHF, FLOAT flHFReference)
{
    FLOAT flA, flB;

    Get1PoleLoPass(0, lGainHF, flHFReference, (FLOAT)max(m_dwSamplesPerSec, MCPX_BASEFREQ), &flA, &flB);

    m_I3dl2Data.IIR[InputIIR].dwCoefficients[0] = ftoi(flA * m_flScale23);
    m_I3dl2Data.IIR[InputIIR].dwCoefficients[1] = ftoi(flB * m_flScale23);
}

// Address: 0x001A62FC
// Status: matching
void CI3dl2Listener::SetReflectionsGain(FLOAT flGain)
{
    for(int i = 0; i < RVB_HW_REFLECTIONS; i++)
    {
        m_I3dl2Data.dwReflectionsOutputGain[i] = ftoi(m_aflReflectionData[i][0] * flGain * m_flScale16);
    }
}

// Address: 0x001A632F
// Status: matching
void CI3dl2Listener::SetReflectionsDelay(FLOAT flDelay)
{
    m_I3dl2Data.dwReflectionsInputDelay[0] = ftoi(flDelay * m_dwSamplesPerSec);
}

// Address: 0x001A634B
// Status: matching
void CI3dl2Listener::SetReverbGain(FLOAT flGain)
{
    m_I3dl2Data.dwShortReverbOutputGain = ftoi(flGain * m_flScale16);
    m_I3dl2Data.dwLongReverbOutputGain = ftoi(flGain * m_flScale16);
}

// Address: 0x001A6380
// Status: matching
void CI3dl2Listener::SetReverbDelay(FLOAT flDelay)
{
    FLOAT f;
    int i;

    m_I3dl2Data.dwShortReverbInputDelay = ftoi(flDelay * m_dwSamplesPerSec);

    for(i = 0; i < RVB_HW_REFLECTIONS; i++)
    {
        f = m_aflReflectionData[i][2] * (FLOAT)m_I3dl2Data.dwShortReverbInputDelay;
        m_I3dl2Data.dwReflectionsInputDelay[1 + i] = ftoi(f);
    }

    for(i = 0; i < RVB_HW_REFLECTIONS; i++)
    {
        f = (m_aflReflectionData[i][3] + m_aflReflectionData[i][4] * flDelay) * m_dwSamplesPerSec;
        m_I3dl2Data.dwReflectionsFeedbackDelay[i] = ftoi(f);
    }
}

// Address: 0x001A6871
// Status: matching
void CI3dl2Listener::SetDecayTimes(FLOAT flDecayTime, FLOAT flDecayHFRatio, FLOAT flHFReference)
{
    int i;
    DSFX_I3DL2REVERB_IIR ReverbIir;
    DSFX_I3DL2REVERB_IIR LongReverbFeedbackIir;

    SetDecayFilter(&ReverbIir, m_I3dl2Data.dwLongReverbFeedbackDelay / 4, flDecayTime, flDecayHFRatio, flHFReference);

    for(i = 0; i < 3; i++)
    {
        m_I3dl2Data.IIR[MainDelayLineLongReverbIIR + i].dwCoefficients[0] = ReverbIir.dwCoefficients[0];
        m_I3dl2Data.IIR[MainDelayLineLongReverbIIR + i].dwCoefficients[1] = ReverbIir.dwCoefficients[1];
    }

    SetDecayFilter(&LongReverbFeedbackIir, m_I3dl2Data.dwLongReverbFeedbackDelay, flDecayTime, flDecayHFRatio, flHFReference);

    for(i = 0; i < RVB_HW_LONGREVERBS; i++)
    {
        m_I3dl2Data.IIR[LongReverbIIR + i].dwCoefficients[0] = LongReverbFeedbackIir.dwCoefficients[0];
        m_I3dl2Data.IIR[LongReverbIIR + i].dwCoefficients[1] = LongReverbFeedbackIir.dwCoefficients[1];
    }

    for(i = 0; i < RVB_HW_SHORTREVERBS; i++)
    {
        SetDecayFilter(&m_I3dl2Data.IIR[ShortReverbIIR + i], m_I3dl2Data.DelayLines[ShortReverbDelayLineID + i].dwLength, flDecayTime, flDecayHFRatio, flHFReference);
    }
}

// Address: 0x001A6410
// Status: matching
void CI3dl2Listener::SetDiffusion(FLOAT flDiffusion)
{
    for(int i = 0; i < RVB_HW_SHORTREVERBS; i++)
    {
        for(int j = 0; j < 2; j++)
        {
            m_I3dl2Data.dwShortReverbInputGain[i * 2 + j] = ftoi(m_aflShortReverbInputFactor[i][j] * flDiffusion * m_flScale23);
        }
    }

    m_I3dl2Data.dwLongReverbCrossfeedGain = ftoi(m_flScale23 * flDiffusion / (RVB_HW_LONGREVERBS + RVB_HW_SHORTREVERBS - 1));
    m_I3dl2Data.dwLongReverbInputGain = ftoi(m_flScale23 * (1.0f - flDiffusion));
}

// The filter that makes a feedback of the given delay decay in the given time, high frequencies faster.
// Address: 0x001A668D
// Status: matching
void CI3dl2Listener::SetDecayFilter(LPDSFX_I3DL2REVERB_IIR pIir, DWORD dwDelay, FLOAT flDecayTime, FLOAT flDecayHFRatio, FLOAT flHFReference)
{
    FLOAT f;
    LONG lGain;
    LONG lGainHF;
    FLOAT flA, flB;

    f = (FLOAT)dwDelay / (FLOAT)m_dwSamplesPerSec;
    f = -6000.0f * (f / flDecayTime);
    lGain = ftoi(f);

    if(flDecayHFRatio < 1.0f)
    {
        f /= flDecayHFRatio;
    }

    lGainHF = ftoi(f);
    lGainHF -= lGain;

    Get1PoleLoPass(lGain, lGainHF, flHFReference, (FLOAT)m_dwSamplesPerSec, &flA, &flB);

    pIir->dwCoefficients[0] = ftoi(flA * m_flScale23);
    pIir->dwCoefficients[1] = ftoi(flB * m_flScale23);
}

// Address: 0x001A6487
// Status: matching
void CI3dl2Listener::Initialize(void)
{
    int i;

    // The effect gives the length of its delay lines in bytes.
    for(i = 0; i < NUMELMS(m_I3dl2Data.DelayLines); i++)
    {
        m_I3dl2Data.DelayLines[i].dwLength--;
        m_I3dl2Data.DelayLines[i].dwLength /= sizeof(DWORD);
        m_I3dl2Data.DelayLines[i].dwLength++;
    }

    m_I3dl2Data.dwChannelCount = 4;

    for(i = 0; i < NUMELMS(m_I3dl2Data.IIR); i++)
    {
        m_I3dl2Data.IIR[i].dwDelay = 0;
    }
}

// Address: 0x001A6948
// Status: matching
void CI3dl2Listener::CalculateI3dl2(void)
{
    FLOAT flDiffusion;
    FLOAT flDensity;
    FLOAT flSize;
    int i, j;

    flDiffusion = m_I3dl2Params.flDiffusion / 100.0f;
    flDensity = m_I3dl2Params.flDensity / 100.0f;

    flSize = (m_I3dl2Params.flDecayTime - 1.0f) * 5.0f;
    flSize *= 2.0f - flDensity;

    if(flSize < 1.0f)
    {
        flSize = 1.0f;
    }

    if(flSize > 60.0f)
    {
        flSize = 60.0f;
    }

    Initialize();
    SetInputFilter(m_I3dl2Params.lRoomHF, m_I3dl2Params.flHFReference);
    SetReflectionsGain(mBToLinear(m_I3dl2Params.lRoom + m_I3dl2Params.lReflections));
    SetReflectionsDelay(m_I3dl2Params.flReflectionsDelay);
    SetReverbGain(mBToLinear(m_I3dl2Params.lRoom + m_I3dl2Params.lReverb));
    SetReverbDelay(m_I3dl2Params.flReverbDelay);
    SetSize(flSize);
    SetDecayTimes(m_I3dl2Params.flDecayTime, m_I3dl2Params.flDecayHFRatio, m_I3dl2Params.flHFReference);
    SetDiffusion(flDiffusion);

    // Round the delays to four samples.
    for(i = 0; i < NUMELMS(m_I3dl2Data.DelayLines); i++)
    {
        m_I3dl2Data.DelayLines[i].dwLength = (m_I3dl2Data.DelayLines[i].dwLength + 1) & ~3;
    }

    for(i = 0; i < NUMELMS(m_I3dl2Data.dwReflectionsInputDelay); i++)
    {
        m_I3dl2Data.dwReflectionsInputDelay[i] = (m_I3dl2Data.dwReflectionsInputDelay[i] + 1) & ~3;
    }

    for(i = 0; i < NUMELMS(m_I3dl2Data.dwLongReverbInputDelay); i++)
    {
        m_I3dl2Data.dwLongReverbInputDelay[i] = (m_I3dl2Data.dwLongReverbInputDelay[i] + 1) & ~3;
    }

    m_I3dl2Data.dwShortReverbInputDelay = (m_I3dl2Data.dwShortReverbInputDelay + 1) & ~3;

    for(i = 0; i < NUMELMS(m_I3dl2Data.dwReflectionsFeedbackDelay); i++)
    {
        m_I3dl2Data.dwReflectionsFeedbackDelay[i] = (m_I3dl2Data.dwReflectionsFeedbackDelay[i] + 1) & ~3;
    }

    m_I3dl2Data.dwLongReverbFeedbackDelay = (m_I3dl2Data.dwLongReverbFeedbackDelay + 1) & ~3;

    for(i = 0; i < NUMELMS(m_I3dl2Data.DelayLines); i++)
    {
        m_I3dl2Data.DelayLines[i].dwLength--;
    }

    // The first reflection delays everything behind it.
    for(i = 1; i < NUMELMS(m_I3dl2Data.dwReflectionsInputDelay); i++)
    {
        m_I3dl2Data.dwReflectionsInputDelay[i] += m_I3dl2Data.dwReflectionsInputDelay[0];
    }

    m_I3dl2Data.dwShortReverbInputDelay += m_I3dl2Data.dwReflectionsInputDelay[0];

    // The taps of the long reverbs count from the start of the main delay line they lie in, and are scaled down to
    // its length when they reach past it.
    DWORD dwEndOfLastBuffer = 0;
    DWORD dwEndOfThisBuffer = 0;

    for(i = 0; i < 4; i++)
    {
        dwEndOfThisBuffer = m_I3dl2Data.dwLongReverbInputDelay[2 * i + 1];

        int nLongestDelay = max(m_I3dl2Data.dwLongReverbInputDelay[2 * i], m_I3dl2Data.dwLongReverbInputDelay[2 * i + 1]);

        if(nLongestDelay - dwEndOfLastBuffer > m_I3dl2Data.DelayLines[MainDelayLineID + i].dwLength)
        {
            FLOAT flTimeScale = (FLOAT)m_I3dl2Data.DelayLines[MainDelayLineID + i].dwLength / (nLongestDelay - dwEndOfLastBuffer);

            m_I3dl2Data.dwLongReverbInputDelay[2 * i] = ftoi((m_I3dl2Data.dwLongReverbInputDelay[2 * i] - dwEndOfLastBuffer) * flTimeScale);
            m_I3dl2Data.dwLongReverbInputDelay[2 * i + 1] = ftoi((m_I3dl2Data.dwLongReverbInputDelay[2 * i + 1] - dwEndOfLastBuffer) * flTimeScale);

            for(j = 0; j < 2; j++)
            {
                m_I3dl2Data.dwLongReverbInputDelay[2 * i + j] = (m_I3dl2Data.dwLongReverbInputDelay[2 * i + j] + 1) & ~3;
            }
        }
        else
        {
            m_I3dl2Data.dwLongReverbInputDelay[2 * i] -= dwEndOfLastBuffer;
            m_I3dl2Data.dwLongReverbInputDelay[2 * i + 1] -= dwEndOfLastBuffer;
        }

        dwEndOfLastBuffer = dwEndOfThisBuffer;
    }

    // No feedback is longer than its delay line.
    for(i = 0; i < RVB_HW_REFLECTIONS; i++)
    {
        if(m_I3dl2Data.dwReflectionsFeedbackDelay[i] > m_I3dl2Data.DelayLines[ReflectionDelayLineID + i].dwLength)
        {
            m_I3dl2Data.dwReflectionsFeedbackDelay[i] = m_I3dl2Data.DelayLines[ReflectionDelayLineID + i].dwLength;
        }
    }

    if(m_I3dl2Data.dwLongReverbFeedbackDelay > m_I3dl2Data.DelayLines[LongReverbDelayLineID].dwLength)
    {
        m_I3dl2Data.dwLongReverbFeedbackDelay = m_I3dl2Data.DelayLines[LongReverbDelayLineID].dwLength;
    }

    // The gains are 24-bit fractions.
    for(i = 0; i < NUMELMS(m_I3dl2Data.dwShortReverbInputGain); i++)
    {
        if((LONG)m_I3dl2Data.dwShortReverbInputGain[i] > 0x7FFFFF)
        {
            m_I3dl2Data.dwShortReverbInputGain[i] = 0x7FFFFF;
        }
        else if((LONG)m_I3dl2Data.dwShortReverbInputGain[i] < -0x7FFFFF)
        {
            m_I3dl2Data.dwShortReverbInputGain[i] = -0x7FFFFF;
        }
    }

    // The effect takes its delays in bytes.
    for(i = 0; i < NUMELMS(m_I3dl2Data.dwReflectionsInputDelay); i++)
    {
        m_I3dl2Data.dwReflectionsInputDelay[i] *= sizeof(DWORD);
    }

    m_I3dl2Data.dwShortReverbInputDelay *= sizeof(DWORD);

    for(i = 0; i < NUMELMS(m_I3dl2Data.dwLongReverbInputDelay); i++)
    {
        m_I3dl2Data.dwLongReverbInputDelay[i] *= sizeof(DWORD);
    }

    for(i = 0; i < NUMELMS(m_I3dl2Data.dwReflectionsFeedbackDelay); i++)
    {
        m_I3dl2Data.dwReflectionsFeedbackDelay[i] *= sizeof(DWORD);
    }

    m_I3dl2Data.dwLongReverbFeedbackDelay *= sizeof(DWORD);
}

// The coefficients of a one pole low pass filter with the given gain at 0 Hz and the given further gain at the
// reference frequency.
// Address: 0x001A64BE
// Status: matching
void CI3dl2Listener::Get1PoleLoPass(LONG lGain, LONG lGainHF, FLOAT flHFReference, FLOAT flSamplesPerSec, FLOAT *pflA, FLOAT *pflB)
{
    static const FLOAT pi = 3.14159265f;
    double fW, fK, fG;
    double fCosW, fA;

    fW = 2.0f * pi * flHFReference / flSamplesPerSec;

    if(lGain <= DSBVOLUME_MIN)
    {
        *pflA = 0.0f;
        *pflB = 0.0f;
    }
    else if(lGain == 0 && lGainHF == 0)
    {
        *pflA = 0.0f;
        *pflB = 1.0f;
    }
    else if(lGainHF == 0)
    {
        *pflA = 0.0f;
        *pflB = mBToLinear(lGain);
    }
    else
    {
        fK = mBToLinear(lGain);
        fG = mBToLinear(2 * lGainHF);
        fCosW = cos(fW);

        fA = (1.0f - fG * fCosW - sqrt(2.0f * fG * (1.0f - fCosW) - fG * fG * (1.0f - fCosW * fCosW))) / (1.0f - fG);

        *pflA = (FLOAT)fA;
        *pflB = (FLOAT)(fK * (1.0f - fA));
    }
}

// Address: 0x001B9FF4
const I3DL2SOURCE CI3dl2Source::m_DefaultI3dl2Data = { 0, 0, 0, 0, 0, 0 };

// Address: 0x001A657D
// Status: matching
CI3dl2Source::CI3dl2Source(const CI3dl2Listener &Listener, REFDSI3DL2BUFFER Params)
    : m_Listener(Listener), m_I3dl2Params(Params)
{
    m_I3dl2Data = m_DefaultI3dl2Data;
}

// The high frequency level of the source starts from lRoom, not lRoomHF.
// Address: 0x001A6738
// Status: matching
void CI3dl2Source::CalculateI3dl2(FLOAT flDistance)
{
    FLOAT flDirectObstructionLevel, flDirectOcclusionLevel;
    FLOAT flDirectHFObstructionLevel, flDirectHFOcclusionLevel;
    FLOAT flReverbFeed;

    flDistance *= m_Listener.m_I3dl2Params.flRoomRolloffFactor;
    flDistance *= m_I3dl2Params.flRoomRolloffFactor;

    flDirectObstructionLevel = (FLOAT)m_I3dl2Params.Obstruction.lHFLevel * m_I3dl2Params.Obstruction.flLFRatio;
    flDirectOcclusionLevel = (FLOAT)m_I3dl2Params.Occlusion.lHFLevel * m_I3dl2Params.Occlusion.flLFRatio;

    m_I3dl2Data.lDirect = m_I3dl2Params.lDirect + ftoi(flDirectObstructionLevel + flDirectOcclusionLevel);

    flDirectHFObstructionLevel = (FLOAT)m_I3dl2Params.Obstruction.lHFLevel * (1.0f - m_I3dl2Params.Obstruction.flLFRatio);
    flDirectHFOcclusionLevel = (FLOAT)m_I3dl2Params.Occlusion.lHFLevel * (1.0f - m_I3dl2Params.Occlusion.flLFRatio);

    m_I3dl2Data.lDirectHF = m_I3dl2Params.lDirectHF + ftoi(flDirectHFObstructionLevel + flDirectHFOcclusionLevel);
    CHECKRANGE(m_I3dl2Data.lDirectHF, DSBVOLUME_MIN, DSBVOLUME_MAX);

    flReverbFeed = flDirectOcclusionLevel;

    if(flDistance > 1.0f)
    {
        flReverbFeed += Math::MetersToVolume(flDistance);
    }

    m_I3dl2Data.lSource = m_I3dl2Params.lRoom + ftoi(flReverbFeed);
    m_I3dl2Data.lSourceHF = m_I3dl2Params.lRoom + ftoi(flDirectHFOcclusionLevel);
    CHECKRANGE(m_I3dl2Data.lSourceHF, DSBVOLUME_MIN, DSBVOLUME_MAX);

    m_I3dl2Data.nDirectIir = Get1PoleLoPass(0, m_I3dl2Data.lDirectHF, m_Listener.m_I3dl2Params.flHFReference, MCPX_BASEFREQ);
    m_I3dl2Data.nReverbIir = Get1PoleLoPass(0, m_I3dl2Data.lSourceHF, m_Listener.m_I3dl2Params.flHFReference, MCPX_BASEFREQ);
}

// The same filter for a voice, whose hardware takes the one coefficient as a 16-bit fraction.
// Address: 0x001A65A0
// Status: matching
INT CI3dl2Source::Get1PoleLoPass(LONG lGain, LONG lGainHF, FLOAT flHFReference, FLOAT flSamplesPerSec)
{
    static const FLOAT pi = 3.14159265f;
    double fG, fW, fCosW;
    FLOAT flA;
    INT nA;

    if(lGain <= DSBVOLUME_MIN)
    {
        nA = 0;
    }
    else if(lGain == 0 && lGainHF == 0)
    {
        nA = 0;
    }
    else if(lGainHF == 0)
    {
        nA = 0;
    }
    else
    {
        fW = 2.0f * pi * flHFReference / flSamplesPerSec;
        fCosW = cos(fW);
        fG = mBToLinear(2 * lGainHF);

        flA = (FLOAT)((1.0f - fG * fCosW - sqrt(2.0f * fG * (1.0f - fCosW) - fG * fG * (1.0f - fCosW * fCosW))) / (1.0f - fG));

        if(flA >= 1.0f)
        {
            nA = 65535;
        }
        else
        {
            nA = ftoi(flA * 65536.0f);
        }
    }

    return nA;
}
